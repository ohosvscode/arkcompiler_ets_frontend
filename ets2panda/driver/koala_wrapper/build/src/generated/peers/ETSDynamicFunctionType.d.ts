import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ETSFunctionType } from "./ETSFunctionType";
export declare abstract class ETSDynamicFunctionType extends ETSFunctionType {
    constructor(pointer: KNativePointer);
}
export declare function isETSDynamicFunctionType(node: AstNode): node is ETSDynamicFunctionType;
//# sourceMappingURL=ETSDynamicFunctionType.d.ts.map