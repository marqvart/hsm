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

#include "silent_state_reporter.h"
#include "direct_event_dispatcher.h"
#include "hsm.h"
#include "initial_transition.h"
#include "leaf_state.h"
#include "state_base.h"
#include "top_state.h"
#include <gtest/gtest.h>

using namespace hsm;
using namespace std;
using namespace testing;

namespace {

enum class Event {};

class Top;

class ExampleHsm : public HSM<ExampleHsm, Top, Event> {
public:
    ExampleHsm();
};

class Top : public TopState<ExampleHsm, Event> {
public:
    static void Initial(ExampleHsm& stateMachine);
};

class S1 : public LeafState<Top, S1> {
};

// State Top
void Top::Initial(ExampleHsm& stateMachine)
{
    InitialTransition<S1> i(stateMachine);
}

ExampleHsm::ExampleHsm()
{
    initial();
}

class TestSilentStateReporter : public Test {
};

class TestState : public StateBase {
public:
    virtual const string& stateName() const;
};

const string& TestState::stateName() const
{
    static string Empty("Empty");
    return Empty;
}

TEST_F(TestSilentStateReporter, silentOutput)
{
    SilentStateReporter silentStateReporter;
    TestState testState;

    silentStateReporter(testState, [](ostream&) {});
}

TEST_F(TestSilentStateReporter, simpleStateMachine)
{
    ExampleHsm hsm;
}

} // unnamed namespace
