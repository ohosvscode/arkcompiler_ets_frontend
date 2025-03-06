import { int32 } from "@koalaui/common";
import { ArrayDecoder, pointer } from "@koalaui/interop";
export declare class NativePtrDecoder extends ArrayDecoder<pointer> {
    getArraySize(blob: pointer): int32;
    disposeArray(blob: pointer): void;
    getArrayElement(blob: pointer, index: int32): pointer;
}
//# sourceMappingURL=nativePtrDecoder.d.ts.map