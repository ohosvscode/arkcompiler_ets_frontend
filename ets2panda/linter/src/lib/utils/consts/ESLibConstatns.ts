
interface TargetESVersionLib {
    ES2017: string[],
    ES2021: string[],
}

export const targetESVersionLib: TargetESVersionLib = {
// When target is es2017, the lib is es2020.
ES2017: ['ES2020'],
ES2021: ['ES2021'],
};
