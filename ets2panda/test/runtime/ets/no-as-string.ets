function ff(o: Object): string {
    return o as string
}

function main(): int {
    try {
        ff(44)
        return 1
    } catch (e) {
        return 0
    }
}
