/*
 * Copyright (c) 2017 GreenWave Systems Inc.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
 * documentation files (the "Software"), to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software,
 * and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
 *
 *   The above copyright notice and this permission notice shall be included in all copies or substantial portions
 *   of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
 * THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#ifndef HSM_QUEUED_EVENT_DISPATCHER_H
#define HSM_QUEUED_EVENT_DISPATCHER_H

#include "event_dispatcher_base.h"
#include <deque>

namespace hsm {

template <typename Event>
class QueuedEventDispatcher : public EventDispatcherBase<Event> {
public:
    using Base                  = EventDispatcherBase<Event>;
    using EventQueue            = std::deque<Event>;
    using EventsInQueueCallback = std::function<void()>;

public:
    QueuedEventDispatcher(
            const typename Base::DispatcherFunction& dispatcherFunction,
            const EventsInQueueCallback& eventsInQueueCallback)
        : EventDispatcherBase<Event>(dispatcherFunction)
        , eventsInQueueCallback_(eventsInQueueCallback)
    {
    }
    void dispatch(Event&& event)
    {
        if (!eventQueue_.empty()) {
            doEnqueue(std::move(event));
            return;
        }
        doDispatch(std::move(event));
    }
    void dispatchQueuedEvent()
    {
        if (eventQueue_.empty()) return;
        Event event(std::move(eventQueue_.front()));
        eventQueue_.pop_front();
        doDispatch(std::move(event));
    }
    void defer(Event&& event)
    {
        deferQueue_.push_back(std::move(event));
    }
    unsigned recall()
    {
        auto recallCount = deferQueue_.size();
        eventQueue_.insert(
                eventQueue_.begin(),
                std::make_move_iterator(deferQueue_.begin()),
                std::make_move_iterator(deferQueue_.end()));
        deferQueue_.clear();
        return recallCount;
    }
    unsigned numDeferredEvents() const
    {
        return deferQueue_.size();
    }
    void afterInitialTransition()
    {
        this->isDispatching_ = false;
        if (!eventQueue_.empty()) eventsInQueueCallback_();
    }

private:
    void doDispatch(Event&& event)
    {
        if (this->isDispatching_) {
            doEnqueue(std::move(event));
            return;
        }
        this->isDispatching_ = true;
        this->dispatcherFunction_(std::move(event));
        this->isDispatching_ = false;
        if (!eventQueue_.empty()) eventsInQueueCallback_();
    }
    void doEnqueue(Event&& event)
    {
        eventQueue_.push_back(std::move(event));
    }

private:
    const EventsInQueueCallback eventsInQueueCallback_;
    EventQueue eventQueue_;
    EventQueue deferQueue_;
};

} // hsm namespace

#endif // HSM_QUEUED_EVENT_DISPATCHER_H
