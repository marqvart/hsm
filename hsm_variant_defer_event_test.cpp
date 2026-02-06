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

#include "hsm.h"
#include "boost_event_visitor.h"
#include "composite_state.h"
#include "initial_transition.h"
#include "leaf_state.h"
#include "queued_event_dispatcher.h"
#include "silent_state_reporter.h"
#include "top_state.h"
#include <boost/variant.hpp>
#include <gmock/gmock.h>

using namespace hsm;
using namespace std;

namespace {

class CallbackHolder {
private:
    function<void()> eventsInQueueMock_;
    function<void()> queueDispatcherFunction_;

public:
    void eventsInQueue()
    {
        eventsInQueueMock_();
    }
    void setEventsInQueueForward(function<void()> f)
    {
        eventsInQueueMock_ = f;
    }
    void setQueueDispatcher(function<void()> queueDispatcherFunction)
    {
        queueDispatcherFunction_ = queueDispatcherFunction;
    }
    void dispatchEventsInQueue()
    {
        queueDispatcherFunction_();
    }
} queueInterface;

struct TestCounters {
    unsigned assignment       = 0;
    unsigned copyConstruction = 0;
    unsigned moveConstruction = 0;
};

class TestEventBase {
public:
    TestEventBase(TestCounters& testCounters)
        : testCounters_(testCounters)
    {
    }

    TestEventBase(const TestEventBase& other)
        : testCounters_(other.testCounters_)
    {
        ++testCounters_.copyConstruction;
    }

    TestEventBase(TestEventBase&& other)
        : testCounters_(other.testCounters_)
    {
        ++testCounters_.moveConstruction;
    }
    TestEventBase& operator=(const TestEventBase& other)
    {
        testCounters_ = other.testCounters_;
        ++testCounters_.assignment;
        return *this;
    }

private:
    TestCounters& testCounters_;
};

struct A : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct B : TestEventBase {
    using TestEventBase::TestEventBase;
};

struct C : TestEventBase {
    using TestEventBase::TestEventBase;
};

using Event = boost::variant<A, B, C>;

class TestHsmMock {
public:
    TestHsmMock()
    {
        testing::InSequence s;
        EXPECT_CALL(*this, S1_entry());
    }
    MOCK_METHOD0(S1_entry, void());
    MOCK_METHOD0(S1_exit, void());
    MOCK_METHOD0(S1_a_sig, void());
    MOCK_METHOD0(S1_b_sig, void());
    MOCK_METHOD0(S1_c_sig, void());
    MOCK_METHOD0(S2_entry, void());
    MOCK_METHOD0(S2_exit, void());
    MOCK_METHOD0(S2_c_sig, void());
    MOCK_METHOD0(S3_entry, void());
    MOCK_METHOD0(S3_exit, void());
    MOCK_METHOD0(S3_c_sig, void());
    MOCK_METHOD0(eventsInQueue, void());
};

template <typename Event>
class QueuedEventTestDispatcher : public hsm::QueuedEventDispatcher<Event> {
public:
    using Base = hsm::QueuedEventDispatcher<Event>;

public:
    QueuedEventTestDispatcher(const typename Base::DispatcherFunction& dispatcherFunction);
};

template <typename Event>
QueuedEventTestDispatcher<Event>::QueuedEventTestDispatcher(const typename Base::DispatcherFunction& dispatcherFunction)
    : hsm::QueuedEventDispatcher<Event>(dispatcherFunction, bind(&CallbackHolder::eventsInQueue, &queueInterface))
{
    queueInterface.setQueueDispatcher(bind(&QueuedEventDispatcher<Event>::dispatchQueuedEvent, this));
}

template <typename StateMachine, typename Top, typename Event>
class HsmTest : public HSM<StateMachine, Top, Event, SilentStateReporter, QueuedEventTestDispatcher<Event>> {
public:
    using Base = HsmTest<StateMachine, Top, Event>;

public:
    HsmTest()
        : HSM<StateMachine, Top, Event, SilentStateReporter, QueuedEventTestDispatcher<Event>>()
    {
    }
};

class Top;

class ExampleVariantDeferEventHsm : public HsmTest<ExampleVariantDeferEventHsm, Top, Event> {
public:
    ExampleVariantDeferEventHsm(TestHsmMock& testHsmMock);

    void queueInterface(int i)
    {
        queueInterface_ = i;
    }
    int queueInterface() const
    {
        return queueInterface_;
    }
    TestHsmMock& testHsmMock() const
    {
        return testHsmMock_;
    }

private:
    int queueInterface_;
    TestHsmMock& testHsmMock_;
};

class Top : public TopState<ExampleVariantDeferEventHsm, Event> {
public:
    static void Initial(ExampleVariantDeferEventHsm& stateMachine);
};

class S0 : public CompositeState<Top, S0> {
public:
    static void Initial(ExampleVariantDeferEventHsm& stateMachine);
};

class S1 : public LeafState<S0, S1> {
public:
    static void Entry(ExampleVariantDeferEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleVariantDeferEventHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static void Exit(ExampleVariantDeferEventHsm& stateMachine);
};

class S2 : public LeafState<S0, S2> {
public:
    static void Entry(ExampleVariantDeferEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleVariantDeferEventHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static void Exit(ExampleVariantDeferEventHsm& stateMachine);
};

class S3 : public LeafState<S0, S3> {
public:
    static void Entry(ExampleVariantDeferEventHsm& stateMachine);
    template <typename CurrentState>
    void handle(ExampleVariantDeferEventHsm& stateMachine, const CurrentState& currentState, Event&& event) const;
    static void Exit(ExampleVariantDeferEventHsm& stateMachine);
};

// State Top
void Top::Initial(ExampleVariantDeferEventHsm& stateMachine)
{
    InitialTransition<S0> i(stateMachine);
}

// State S0
void S0::Initial(ExampleVariantDeferEventHsm& stateMachine)
{
    InitialTransition<S1> i(stateMachine);
}

// State S1
void S1::Entry(ExampleVariantDeferEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S1_entry();
}

template <typename CurrentState>
void S1::handle(ExampleVariantDeferEventHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](A&) {
                Transition<CurrentState, S2> t(stateMachine);
                stateMachine.testHsmMock().S1_a_sig();
            },
            [&stateMachine](B&) {
                Transition<CurrentState, S3> t(stateMachine);
                stateMachine.testHsmMock().S1_b_sig();
            },
            [&stateMachine](C&) {
                Transition<CurrentState, S1> t(stateMachine);
                stateMachine.testHsmMock().S1_c_sig();
            },
            [this, &stateMachine, &currentState](auto& e) {
                this->handleInSuperState(stateMachine, currentState, move(e));
            });
}

void S1::Exit(ExampleVariantDeferEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S1_exit();
}

// State S2
void S2::Entry(ExampleVariantDeferEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S2_entry();
}

template <typename CurrentState>
void S2::handle(ExampleVariantDeferEventHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](C&) {
                Transition<CurrentState, S1> t(stateMachine);
                stateMachine.testHsmMock().S2_c_sig();
            },
            [&stateMachine, &currentState](auto& e) { stateMachine.defer(move(e)); });
}

void S2::Exit(ExampleVariantDeferEventHsm& stateMachine)
{
    stateMachine.recall();
    stateMachine.testHsmMock().S2_exit();
}

// State S3
void S3::Entry(ExampleVariantDeferEventHsm& stateMachine)
{
    stateMachine.testHsmMock().S3_entry();
}

template <typename CurrentState>
void S3::handle(ExampleVariantDeferEventHsm& stateMachine, const CurrentState& currentState, Event&& event) const
{
    ApplyBoostEventVisitor(
            std::move(event),
            [&stateMachine](C&) {
                Transition<CurrentState, S1> t(stateMachine);
                stateMachine.testHsmMock().S3_c_sig();
            },
            [&stateMachine, &currentState](auto& e) { stateMachine.defer(move(e)); });
}

void S3::Exit(ExampleVariantDeferEventHsm& stateMachine)
{
    stateMachine.recall();
    stateMachine.testHsmMock().S3_exit();
}

ExampleVariantDeferEventHsm::ExampleVariantDeferEventHsm(TestHsmMock& testHsmMock)
    : HsmTest<ExampleVariantDeferEventHsm, Top, Event>()
    , queueInterface_(0)
    , testHsmMock_(testHsmMock)
{
    initial();
}

class TestVariantDeferEventHsm : public testing::Test {
public:
    TestVariantDeferEventHsm()
        : exampleHsm(testHsmMock)
    {
        queueInterface.setEventsInQueueForward(bind(&TestHsmMock::eventsInQueue, &testHsmMock));
    }

public:
    TestHsmMock testHsmMock;
    ExampleVariantDeferEventHsm exampleHsm;
};

TEST_F(TestVariantDeferEventHsm, eventsABCGetsToStateS3)
{
    TestCounters testCounters;
    TestCounters testCountersC;
    testing::InSequence s;
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_a_sig());
    EXPECT_CALL(testHsmMock, S2_entry());
    exampleHsm.dispatch(A(testCounters));
    exampleHsm.dispatch(B(testCounters));
    EXPECT_CALL(testHsmMock, S2_exit());
    EXPECT_CALL(testHsmMock, S2_c_sig());
    EXPECT_CALL(testHsmMock, S1_entry());
    EXPECT_CALL(testHsmMock, eventsInQueue());
    exampleHsm.dispatch(C(testCountersC));
    EXPECT_EQ(0u, testCountersC.assignment);
    EXPECT_EQ(0u, testCountersC.copyConstruction);
    EXPECT_EQ(1u, testCountersC.moveConstruction);
    EXPECT_CALL(testHsmMock, S1_exit());
    EXPECT_CALL(testHsmMock, S1_b_sig());
    EXPECT_CALL(testHsmMock, S3_entry());
    queueInterface.dispatchEventsInQueue();
    ASSERT_TRUE(exampleHsm.isCurrentState(S3::instance()));
    EXPECT_EQ(0u, testCountersC.assignment);
    EXPECT_EQ(0u, testCountersC.copyConstruction);
    EXPECT_EQ(1u, testCountersC.moveConstruction);
}

} // unnamed namespace
