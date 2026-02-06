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

#include "is_event_one_of.h"
#include <gtest/gtest.h>

using namespace hsm;
using namespace std;

namespace {

struct AnEvent {
};
struct AnotherEvent {
};
struct YetAnotherEvent {
};

TEST(TestIsEventOneOf, success)
{
    ASSERT_TRUE((IsEventOneOf<AnEvent, AnEvent>::value));
    ASSERT_TRUE((IsEventOneOf<AnEvent, AnEvent, AnotherEvent>::value));
    ASSERT_TRUE((IsEventOneOf<AnotherEvent, AnEvent, AnotherEvent>::value));
    ASSERT_TRUE((IsEventOneOf<YetAnotherEvent, AnEvent, AnotherEvent, YetAnotherEvent>::value));
}

TEST(TestIsEventOneOf, failure)
{
    ASSERT_FALSE((IsEventOneOf<AnEvent>::value));
    ASSERT_FALSE((IsEventOneOf<AnEvent, AnotherEvent>::value));
    ASSERT_FALSE((IsEventOneOf<AnEvent, AnotherEvent, YetAnotherEvent>::value));
}

} // unnamed namespace
