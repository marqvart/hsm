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

#ifndef HSM_HSM_H
#define HSM_HSM_H

#include "hsm_base.h"
#include "state_base.h"
#include "top_state.h"
#include <functional>
#include <iosfwd>

namespace hsm {

template <typename>
class DirectEventDispatcher;
class SilentStateReporter;
template <typename>
class InitialTransition;

template <typename StateMachine,
          typename TopStateClass,
          typename Event,
          typename StateReporter   = SilentStateReporter,
          typename EventDispatcher = DirectEventDispatcher<Event>>
class HSM : public HSMBase {
public:
    using Base      = HSM<StateMachine, TopStateClass, Event, StateReporter, EventDispatcher>;
    using Top       = TopStateClass;
    using EventType = Event;

public:
    HSM()
        : eventDispatcher_(
                  std::bind(
                          &HSM<StateMachine, TopStateClass, Event, StateReporter, EventDispatcher>::internalDispatch,
                          this,
                          std::placeholders::_1))
        , currentState_(nullptr)
    {
    }
    HSM(StateReporter stateReporter)
        : eventDispatcher_(
                  std::bind(
                          &HSM<StateMachine, TopStateClass, Event, StateReporter, EventDispatcher>::internalDispatch,
                          this,
                          std::placeholders::_1))
        , currentState_(nullptr)
        , stateReporter_(std::move(stateReporter))
    {
    }
    virtual ~HSM() = default;
    virtual unsigned numDeferredEvents() const final
    {
        return GetNumDeferredEvents(eventDispatcher_, 0);
    }
    virtual const std::string& currentStateName() const final
    {
        return GetCurrentStateName(stateReporter_, 0);
    }
    bool isCurrentState(const StateBase& state) const
    {
        return currentState_ == &state;
    }
    void dispatch(Event&& event)
    {
        eventDispatcher_.dispatch(std::move(event));
    }
    void defer(Event&& event)
    {
        stateReporter_.defer(event, [this](std::ostream& os) { this->outputContextInfo(os); });
        eventDispatcher_.defer(std::move(event));
    }
    void recall()
    {
        const auto recallCount = eventDispatcher_.recall();
        if (recallCount) {
            stateReporter_.recall(recallCount, [this](std::ostream& os) { this->outputContextInfo(os); });
        }
    }
    // If the StateMachine needs one (or more) history states, it needs to implement a place to store the
    // history. This is done through implementation of setCurrentHistory and lookupCurrentHistory.
    virtual void setCurrentHistory(unsigned uniqueStateId, std::function<void()> historyTransition)
    {
    }
    virtual std::function<void()> lookupCurrentHistory(unsigned uniqueStateId) const
    {
        return std::function<void()>{};
    }

protected:
    virtual void outputContextInfo(std::ostream& os)
    {
    }
    void initial()
    {
        {
            InitialTransition<TopStateClass> i(static_cast<StateMachine&>(*this));
        }
        eventDispatcher_.afterInitialTransition();
    }

private:
    template <typename, typename>
    friend class LeafState;
    void setState(const TopState<StateMachine, Event>& state)
    {
        currentState_ = &state;
        stateReporter_(*currentState_, [this](std::ostream& os) { this->outputContextInfo(os); });
    }
    void internalDispatch(Event&& event)
    {
        stateReporter_.dispatch(event, [this](std::ostream& os) { this->outputContextInfo(os); });
        currentState_->handler(static_cast<StateMachine&>(*this), std::move(event));
    }
    template <typename EventDispatcherType>
    static auto GetNumDeferredEvents(const EventDispatcherType& eventDispatcher, int)
            -> decltype(eventDispatcher.numDeferredEvents())
    {
        return eventDispatcher.numDeferredEvents();
    }
    template <typename EventDispatcherType>
    static unsigned GetNumDeferredEvents(const EventDispatcherType& eventDispatcher, long)
    {
        return 0;
    }
    template <typename StateReporterType>
    static auto GetCurrentStateName(const StateReporterType& stateReporter, int)
            -> decltype(stateReporter.currentStateName())
    {
        return stateReporter.currentStateName();
    }
    template <typename StateReporterType>
    static const std::string& GetCurrentStateName(const StateReporterType& stateReporter, long)
    {
        static const std::string NoStateName = "<StateReporter did not support currentStateName()>";
        return NoStateName;
    }

private:
    EventDispatcher eventDispatcher_;
    const TopState<StateMachine, Event>* currentState_;
    StateReporter stateReporter_;
};

} // hsm namespace

#endif // HSM_HSM_H
