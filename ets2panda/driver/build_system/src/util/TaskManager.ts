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

import * as Process from 'child_process';
import * as os from 'os';

import { DEFAULT_WORKER_NUMS } from '../pre_define';
import { Logger } from '../logger';
import { Worker as JSThreadWorker } from 'worker_threads';
import { CompileJobInfo } from '../types';
import { DriverError } from './error'

export interface Task<PayloadT> {
    id: string;
    payload: PayloadT;
    resolve: (result: true) => void;
    reject: (error: Object) => void;
}

export interface WorkerInfo {
    worker: DriverWorker;
    id: number;
    currentTaskId?: string;
    isIdle: boolean;
    isKilled: boolean;
}

type OnWorkerExitCallback<PayloadT> = (
    workerInfo: WorkerInfo,
    code: number | null,
    runningTasks: Map<string, Task<PayloadT>>
) => void;

interface WorkerMessage {
    job: CompileJobInfo;
    success: boolean;
}

interface DriverWorker {
    on(msg: string, listener: (...args: any) => void): DriverWorker;
    send(msgType: string, data?: any): boolean;
    stop(...args: any): number;
    getId(): number;
}

export class DriverThread implements DriverWorker {
    private thread: JSThreadWorker;

    constructor(workerPath: string, ...args: any) {
        this.thread = new JSThreadWorker(workerPath, ...args);
    }
    on(msg: string, listener: (...args: any) => void): DriverThread {
        console.log("[DEBUG] on START")
        this.thread.on(msg, listener);
        console.log("[DEBUG] on FINISH")
        return this;
    }
    send(msgType: string, data?: any): boolean {
        console.log("[DEBUG] send START")
        console.log("[DEBUG] send msgType", msgType)
        console.log("[DEBUG] send data", data)
        this.thread.postMessage({ type: msgType, data: data });
        console.log("[DEBUG] send FINISH")
        return true
    }
    stop(): number {
        let res = 0;
        (async () => {
            await this.thread.terminate().then((value: number) => { res = value; })
        })();
        return res;
    }
    getId(): number {
        return this.thread.threadId;
    }
}

export class DriverProcess implements DriverWorker {
    private process: Process.ChildProcess;

    constructor(workerPath: string) {
        this.process = Process.fork(workerPath, {
            stdio: ['inherit', 'inherit', 'inherit', 'ipc']
        });
    }
    on(msg: string, listener: (...args: any) => void): DriverProcess {
        this.process.on(msg, listener);
        return this;
    }
    send(msgType: string, data?: any): boolean {
        return this.process.send({ type: msgType, data: data });
    }
    stop(): number {
        this.process.kill();
        return 0;
    }
    getId(): number {
        return this.process.pid!;
    }
}

class WorkerFactory {
    static spawnWorker<WorkerT extends DriverWorker>(type: { new(...args: any): WorkerT; }, ...args: any): WorkerT {
        return new type(...args);
    }
}

export class TaskManager<PayloadT> {
    private workers: WorkerInfo[] = [];
    private idleWorkers: WorkerInfo[] = [];
    private taskQueue: Task<PayloadT>[] = [];
    private runningTasks = new Map<string, Task<PayloadT>>();
    private maxWorkers = DEFAULT_WORKER_NUMS;
    private onWorkerExit: OnWorkerExitCallback<PayloadT>;

    constructor(onWorkerExit: OnWorkerExitCallback<PayloadT>, maxWorkers?: number) {
        const cpuCount = Math.max(os.cpus().length - 1, 1);

        this.onWorkerExit = onWorkerExit;

        if (maxWorkers !== undefined) {
            this.maxWorkers = Math.min(maxWorkers, cpuCount);
        } else {
            this.maxWorkers = DEFAULT_WORKER_NUMS;
        }
    }

    public startWorkers<WorkerT extends DriverWorker>(type: { new(...args: any): WorkerT; }, ...args: any): void {
        for (let i = 0; i < this.maxWorkers; i++) {
            const worker: WorkerT = WorkerFactory.spawnWorker(type, ...args);

            const workerInfo: WorkerInfo = { worker, id: worker.getId(), isKilled: false, isIdle: true };

            worker.on('message', (job: CompileJobInfo) => {
                const task = this.runningTasks.get(job.id);
                task?.resolve(true);
                this.runningTasks.delete(job.id);
                workerInfo.currentTaskId = undefined;
                this.idleWorkers.push(workerInfo);
                this.dispatchNext();
            });

            worker.on('exit', (code: number) => {
                if (workerInfo.isKilled) {
                    return;
                }
                if (this.onWorkerExit) {
                    this.onWorkerExit(workerInfo, code, this.runningTasks);
                    return;
                }
            });

            worker.on('error', (error: DriverError) => {
                this.shutdownWorkers();
                Logger.getInstance().printErrorAndExit(error.logData);
            });

            this.workers.push(workerInfo);
            this.idleWorkers.push(workerInfo);
        }

        this.dispatchNext();
    }


    private dispatchNext(): void {
        while (this.taskQueue.length > 0 && this.idleWorkers.length > 0) {
            const task = this.taskQueue.shift()!;
            const workerInfo = this.idleWorkers.shift()!;

            this.runningTasks.set(task.id, task);
            workerInfo.currentTaskId = task.id;

            workerInfo.worker.send('ASSIGN_TASK', { id: task.id, payload: task.payload });
        }
    }

    public submitJob(id: string, payload: PayloadT): Promise<true> {
        return new Promise<true>((resolve, reject) => {
            const task: Task<PayloadT> = {
                id,
                payload,
                resolve,
                reject,
            };
            this.taskQueue.push(task);
            this.dispatchNext();
        });
    }

    public async shutdownWorkers(): Promise<void> {
        await Promise.all(this.workers.map((workerInfo) =>
            new Promise<void>((res) => {
                workerInfo.isKilled = true;
                workerInfo.worker.stop();
                res();
            })
        ));
        this.workers = [];
        this.idleWorkers = [];
        this.runningTasks.clear();
        this.taskQueue = [];
    }
}
