import { KNativePointer } from "@koalaui/interop";
import { Es2pandaContextState } from "../../generated/Es2pandaEnums";
import type { AstNode } from "../peers/AstNode";
import type { AnnotationUsage } from "../../generated";
export declare function proceedToState(state: Es2pandaContextState): void;
export declare function startChecker(): boolean;
export declare function recheckSubtree(node: AstNode): void;
export declare function rebindSubtree(node: AstNode): void;
export declare function getDecl(node: AstNode): AstNode | undefined;
export declare function getAnnotations(node: AstNode): readonly AnnotationUsage[];
export declare function getOriginalNode(node: AstNode): AstNode;
export declare function getFileName(): string;
export declare function destroyConfig(config: KNativePointer): void;
export declare function setAllParents(ast: AstNode): void;
//# sourceMappingURL=public.d.ts.map