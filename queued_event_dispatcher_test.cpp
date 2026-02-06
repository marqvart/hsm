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

#include "queued_event_dispatcher.h"
#include <gmock/gmock.h>

using namespace hsm;
using namespace std;
using namespace testing;

namespace {

enum class Event {
    first,
    second,
    third,
    fourth,
};

ostream& operator<<(ostream& os, Event e)
{
    switch (e) {
    case Event::first: os << "first"; break;
    case Event::second: os << "second"; break;
    case Event::third: os << "third"; break;
    case Event::fourth: os << "fourth"; break;
    }
    return os;
}

class TestQueuedEventDispatcher : public Test {
public:
    TestQueuedEventDispatcher()
        : eventDispatcher(
                  [this](Event&& e) { dispatchFunctionMock(move(e)); },
                  bind(&TestQueuedEventDispatcher::eventsInQueueCallback, this))
    {
        eventDispatcher.afterInitialTransition();
    }
    MOCK_METHOD1(dispatchFunction, void(const Event&));
    MOCK_METHOD0(eventsInQueueCallback, void());
    void dispatchFunctionMock(Event&& event)
    {
        dispatchFunction(event);
    }

    QueuedEventDispatcher<Event> eventDispatcher;
};

TEST_F(TestQueuedEventDispatcher, dispatchWhilePerformingInitialTransition)
{
    QueuedEventDispatcher<Event> eventDispatcher2(
            [this](Event&& e) { dispatchFunctionMock(move(e)); },
            bind(&TestQueuedEventDispatcher::eventsInQueueCallback, this));
    eventDispatcher2.dispatch(Event::first);
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher2.afterInitialTransition();
    Mock::VerifyAndClearExpectations(this);

    EXPECT_CALL(*this, dispatchFunction(Event::first));
    eventDispatcher2.dispatchQueuedEvent();
}

TEST_F(TestQueuedEventDispatcher, normalDispatch)
{
    EXPECT_CALL(*this, dispatchFunction(Event::first));
    eventDispatcher.dispatch(Event::first);
}

TEST_F(TestQueuedEventDispatcher, queuedDispatch)
{
    EXPECT_CALL(*this, dispatchFunction(Event::first))
            .WillOnce(Invoke([this](const Event&) { eventDispatcher.dispatch(Event::second); }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatch(Event::first);
    Mock::VerifyAndClearExpectations(this);

    EXPECT_CALL(*this, dispatchFunction(Event::second));
    eventDispatcher.dispatchQueuedEvent();
    Mock::VerifyAndClearExpectations(this);

    eventDispatcher.dispatchQueuedEvent();
}

TEST_F(TestQueuedEventDispatcher, queuedRecursiveDispatch)
{
    EXPECT_CALL(*this, dispatchFunction(Event::first))
            .WillOnce(Invoke([this](const Event&) { eventDispatcher.dispatch(Event::second); }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatch(Event::first);
    Mock::VerifyAndClearExpectations(this);

    EXPECT_CALL(*this, dispatchFunction(Event::second))
            .WillOnce(Invoke([this](const Event&) { eventDispatcher.dispatch(Event::third); }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatchQueuedEvent();
    Mock::VerifyAndClearExpectations(this);

    EXPECT_CALL(*this, dispatchFunction(Event::third));
    eventDispatcher.dispatchQueuedEvent();
}

TEST_F(TestQueuedEventDispatcher, dispatchWithQueuedEvents)
{
    EXPECT_CALL(*this, dispatchFunction(Event::first))
            .WillOnce(Invoke([this](const Event&) { eventDispatcher.dispatch(Event::second); }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatch(Event::first);
    Mock::VerifyAndClearExpectations(this);
    // dispatchFunction will not be called since Event::second is in queue
    EXPECT_CALL(*this, dispatchFunction(_)).Times(0);
    eventDispatcher.dispatch(Event::third);
    Mock::VerifyAndClearExpectations(this);
    EXPECT_CALL(*this, eventsInQueueCallback());
    EXPECT_CALL(*this, dispatchFunction(Event::second));
    eventDispatcher.dispatchQueuedEvent();
    Mock::VerifyAndClearExpectations(this);
    EXPECT_CALL(*this, dispatchFunction(Event::third));
    eventDispatcher.dispatchQueuedEvent();
}

TEST_F(TestQueuedEventDispatcher, defer)
{
    EXPECT_CALL(*this, dispatchFunction(Event::first))
            .WillOnce(Invoke([this](const Event&) { eventDispatcher.defer(Event::second); }));
    eventDispatcher.dispatch(Event::first);
    Mock::VerifyAndClearExpectations(this);
    EXPECT_EQ(1U, eventDispatcher.numDeferredEvents());

    EXPECT_CALL(*this, dispatchFunction(Event::third))
            .WillOnce(Invoke([this](const Event&) {
                EXPECT_EQ(1U, eventDispatcher.recall());
                EXPECT_EQ(0U, eventDispatcher.numDeferredEvents());
            }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatch(Event::third);
    Mock::VerifyAndClearExpectations(this);

    EXPECT_CALL(*this, dispatchFunction(Event::second));
    eventDispatcher.dispatchQueuedEvent();
}

TEST_F(TestQueuedEventDispatcher, defer_recallWithNoDeferedEvents)
{
    EXPECT_EQ(0U, eventDispatcher.numDeferredEvents());
    EXPECT_EQ(0U, eventDispatcher.recall());
    eventDispatcher.dispatchQueuedEvent();
}

TEST_F(TestQueuedEventDispatcher, recallWithQueuedEvents)
{
    EXPECT_CALL(*this, dispatchFunction(Event::first))
            .WillOnce(Invoke([this](const Event&) {
                eventDispatcher.dispatch(Event::second);
                eventDispatcher.dispatch(Event::third);
                eventDispatcher.defer(Event::fourth);
            }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatch(Event::first);
    Mock::VerifyAndClearExpectations(this);

    EXPECT_CALL(*this, dispatchFunction(Event::second))
            .WillOnce(Invoke([this](const Event&) { EXPECT_EQ(1U, eventDispatcher.recall()); }));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatchQueuedEvent();
    Mock::VerifyAndClearExpectations(this);
    EXPECT_CALL(*this, dispatchFunction(Event::fourth));
    EXPECT_CALL(*this, eventsInQueueCallback());
    eventDispatcher.dispatchQueuedEvent();
    Mock::VerifyAndClearExpectations(this);
    EXPECT_CALL(*this, dispatchFunction(Event::third));
    eventDispatcher.dispatchQueuedEvent();
    Mock::VerifyAndClearExpectations(this);
}

} // unnamed namespace
