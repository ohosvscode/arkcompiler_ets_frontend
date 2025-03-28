/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "common-interop.h"
#include "callback-resource.h"
#include <deque>
#include <unordered_map>
#include <algorithm>
#include <stdexcept>

static bool g_needReleaseFront = false;
static std::deque<CallbackEventKind> g_callbackEventsQueue;
static std::deque<CallbackBuffer> g_callbackCallSubqueue;
static std::deque<InteropInt32> g_callbackResourceSubqueue;

void EnqueueCallback(const CallbackBuffer *event)
{
    g_callbackEventsQueue.push_back(EVENT_CALL_CALLBACK);
    g_callbackCallSubqueue.push_back(*event);
}

void HoldManagedCallbackResource(InteropInt32 resourceId)
{
    g_callbackEventsQueue.push_back(EVENT_HOLD_MANAGED_RESOURCE);
    g_callbackResourceSubqueue.push_back(resourceId);
}

void ReleaseManagedCallbackResource(InteropInt32 resourceId)
{
    g_callbackEventsQueue.push_back(EVENT_RELEASE_MANAGED_RESOURCE);
    g_callbackResourceSubqueue.push_back(resourceId);
}

KInt impl_CheckCallbackEvent(KByte *result, [[maybe_unused]] KInt size)
{
    if (g_needReleaseFront) {
        switch (g_callbackEventsQueue.front()) {
            case EVENT_CALL_CALLBACK:
                g_callbackCallSubqueue.front().resourceHolder.release();
                g_callbackCallSubqueue.pop_front();
                break;
            case EVENT_HOLD_MANAGED_RESOURCE:
            case EVENT_RELEASE_MANAGED_RESOURCE:
                g_callbackResourceSubqueue.pop_front();
                break;
            default:
                throw std::runtime_error("Unknown event kind");
        }
        g_callbackEventsQueue.pop_front();
        g_needReleaseFront = false;
    }
    if (g_callbackEventsQueue.empty()) {
        return 0;
    }
    const CallbackEventKind frontEventKind = g_callbackEventsQueue.front();
    std::copy_n(&frontEventKind, 4U, result);
    switch (frontEventKind) {
        case EVENT_CALL_CALLBACK:
            std::copy_n(g_callbackCallSubqueue.front().buffer, sizeof(CallbackBuffer::buffer), result + 4U);
            break;
        case EVENT_HOLD_MANAGED_RESOURCE:
        case EVENT_RELEASE_MANAGED_RESOURCE: {
            const InteropInt32 resourceId = g_callbackResourceSubqueue.front();
            std::copy_n(&resourceId, 4U, result + 4U);
            break;
        }
        default:
            throw std::runtime_error("Unknown event kind");
    }
    g_needReleaseFront = true;
    return 1;
}
TS_INTEROP_2(CheckCallbackEvent, KInt, KByte *, KInt)

void impl_ReleaseCallbackResource(InteropInt32 resourceId)
{
    ReleaseManagedCallbackResource(resourceId);
}
TS_INTEROP_V1(ReleaseCallbackResource, KInt)

void impl_HoldCallbackResource(InteropInt32 resourceId)
{
    HoldManagedCallbackResource(resourceId);
}
TS_INTEROP_V1(HoldCallbackResource, KInt)
