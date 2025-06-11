import { add } from 'hspA'

export function sub(a: number, b: number) {
  let sum = add(a, b)
  console.log(sum)
  return a - b
}