function lexicalOrder(n: number): number[] {
    let numbers: number[] = [];

    for(let i = 1; i <= n; ++i) {
        numbers.push(i);
    }

    numbers.sort();

    return numbers;
};