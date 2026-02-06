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

#ifndef HSM_EVENT_DISPATCHER_BASE_H
#define HSM_EVENT_DISPATCHER_BASE_H

#include <functional>

namespace hsm {

template <typename Event>
class EventDispatcherBase {
public:
    using DispatcherFunction = std::function<void(Event&&)>;

public:
    EventDispatcherBase(const DispatcherFunction& dispatcherFunction)
        : dispatcherFunction_(dispatcherFunction)
        , isDispatching_(true)
    {
    }

protected:
    const DispatcherFunction dispatcherFunction_;
    bool isDispatching_;
};

} // hsm namespace

#endif // HSM_EVENT_DISPATCHER_BASE_H_
