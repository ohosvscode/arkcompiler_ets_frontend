import { KNativePointer as KPtr, KInt } from "@koalaui/interop";
export declare class InteropNativeModule {
    _StringLength(ptr: KPtr): KInt;
    _StringData(ptr: KPtr, buffer: KPtr, length: KInt): void;
    _GetStringFinalizer(): KPtr;
    _InvokeFinalizer(ptr: KPtr, finalizer: KPtr): void;
    _GetPtrVectorSize(ptr: KPtr): KInt;
    _GetPtrVectorElement(ptr: KPtr, index: KInt): KPtr;
}
export declare function initInterop(): InteropNativeModule;
//# sourceMappingURL=InteropNativeModule.d.ts.map