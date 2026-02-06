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

#include "direct_event_dispatcher.h"
#include <gmock/gmock.h>

using namespace hsm;
using namespace std;
using namespace testing;

namespace {

enum class Event { loop };

class TestDirectEventDispatcher : public Test {
public:
    TestDirectEventDispatcher()
        : eventDispatcher([this](Event&& e) { dispatchFunctionMock(move(e)); })
    {
    }
    MOCK_METHOD1(dispatchFunction, void(Event&));
    void dispatchFunctionMock(Event&& event)
    {
        dispatchFunction(event);
    }

    Event testEvent = Event::loop;
    DirectEventDispatcher<Event> eventDispatcher;
};

TEST_F(TestDirectEventDispatcher, normalDispatch)
{
    eventDispatcher.afterInitialTransition();
    EXPECT_CALL(*this, dispatchFunction(testEvent));
    eventDispatcher.dispatch(Event::loop);
}

TEST_F(TestDirectEventDispatcher, dispatchWhileDispatching)
{
    eventDispatcher.afterInitialTransition();
    ASSERT_DEATH(
            [this]() {
                EXPECT_CALL(*this, dispatchFunction(testEvent))
                        .WillOnce(WithoutArgs(Invoke([this]() { eventDispatcher.dispatch(Event::loop); })));
                eventDispatcher.dispatch(Event::loop);
            }(),
            ".*Assertion `false' failed.");
}

TEST_F(TestDirectEventDispatcher, dispatchBeforeInitialTransitionCompleted)
{
    ASSERT_DEATH(
            [this]() {
                EXPECT_CALL(*this, dispatchFunction(testEvent))
                        .WillOnce(WithoutArgs(Invoke([this]() { eventDispatcher.dispatch(Event::loop); })));
                eventDispatcher.dispatch(Event::loop);
            }(),
            ".*Assertion `false' failed.");
}

} // unnamed namespace
