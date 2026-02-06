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

#ifndef HSM_TOP_STATE_H
#define HSM_TOP_STATE_H

#include "state_base.h"

namespace hsm {

template <typename StateMachine, typename Event>
class TopState : public StateBase {
public:
    using StateMachineType = StateMachine;
    using EventType        = Event;
    using Super            = void;

public:
    virtual ~TopState() = default;
    virtual void handler(StateMachine& stateMachine, Event&& event) const = 0;

protected:
    template <typename CurrentState>
    static void UpdateHistory(StateMachine&, const CurrentState&)
    {
    }
    template <typename CurrentState>
    void handle(StateMachine&, const CurrentState&, Event&&) const
    {
    }
    template <typename>
    friend class InitialTransition;
    static void Initial(StateMachine& stateMachine); // no implementation
    static void Entry(StateMachine& stateMachine)
    {
    }
    static void Exit(StateMachine& stateMachine)
    {
    }
};

} // hsm namespace

#endif // HSM_TOP_STATE_H
