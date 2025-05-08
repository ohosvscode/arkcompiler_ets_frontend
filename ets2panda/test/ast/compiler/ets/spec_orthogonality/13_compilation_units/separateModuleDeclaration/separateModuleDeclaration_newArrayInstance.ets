/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * CHAPTER 13.1
 * separateModuleDeclaration:
 *     importDirective* (topDeclaration | topLevelStatements | exportDirective)*
 *     ;
 *
 * CHAPTER 17.3
 * newArrayInstance:
 *     'new' arrayElementType dimensionExpression+ (arrayElement)?
 *     ;
 */

enum Status {
    PENDING = "Pending",
    SUCCESS = "Success",
    FAILED = "Failed"
}

function createStatusArray(): Status[] {
    const statusArray: Status[] = new Array<Status>(3);
    statusArray[0] = Status.PENDING;
    statusArray[1] = Status.SUCCESS;
    statusArray[2] = Status.FAILED;
    return statusArray;
}
