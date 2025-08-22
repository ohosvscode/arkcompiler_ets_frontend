## void类型只能用在返回类型的场景

**规则：** `arkts-limited-void-type`

**规则解释：**

在ArkTS1.1中，`void`是一个类型。在ArkTS1.2中，`void`不再是类型，它没有实体，只能用作函数、方法和lambda表达式的返回类型，表示不返回任何值。

**变更原因：**

在ArkTS1.1中，void类型可以在多个场景中使用。

在ArkTS1.2中，void只能使用在返回类型的场景，且void类型没有实体。

**适配建议：**

不要在函数返回类型之外的场景下使用void。

**示例：**

**ArkTS1.1**
```typescript
// 示例1：void类型变量声明
let s: void = foo();

// 示例2：void联合类型
let t: void | number = foo();

// 示例3：泛型参数中使用void
function process<T>(input: T): T {
  return input;
}
let result = process<void>(foo());

// 示例4：类型别名
type VoidAlias = void;

// 示例5：对象属性
let { x }: { x: void } = { x: foo() };

// 示例6：void类型参数
function execute(callback: void) {
  callback();
}

// 示例7：类型断言
let x = fun() as void;

// 示例8：函数返回类型
function foo(): void{};
```

**ArkTS1.2**
```typescript
// 函数返回类型-普通函数
function foo(): void {}
foo();

// 函数返回类型-箭头函数
function execute(callback: () => void) {
  callback();
}
execute(foo);
```