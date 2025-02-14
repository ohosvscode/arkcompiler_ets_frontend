@Entry
@Component
struct Test {
  @State TestColor: Color = Color.Red
  build() {
    Button('按钮')
      .backgroundColor(this.TestColor)
  }
}