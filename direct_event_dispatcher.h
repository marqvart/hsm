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

#ifndef HSM_DIRECT_EVENT_DISPATCHER_H
#define HSM_DIRECT_EVENT_DISPATCHER_H

#include "event_dispatcher_base.h"
#include <cassert>

namespace hsm {

template <typename Event>
class DirectEventDispatcher : public EventDispatcherBase<Event> {
public:
    using EventDispatcherBase<Event>::EventDispatcherBase;
    void dispatch(Event&& event)
    {
        if (this->isDispatching_) {
            assert(false); // dispatch called before previous dispatch finished. RTC broken
        }
        this->isDispatching_ = true;
        this->dispatcherFunction_(std::move(event));
        this->isDispatching_ = false;
    }
    void afterInitialTransition()
    {
        this->isDispatching_ = false;
    }
};

} // hsm namespace

#endif // HSM_DIRECT_EVENT_DISPATCHER_H
