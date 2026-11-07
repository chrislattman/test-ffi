var nodejs_ffi = require("bindings")("nodejs_ffi.node");

class Fraction {
    numerator: number;
    denominator: number;
    str: string;
    printFunc: Function;
    inBytes: Buffer;
    outBytes: Buffer;

    constructor(numerator: number, denominator: number, str: string, printFunc: Function, inBytes: Buffer) {
        this.numerator = numerator;
        this.denominator = denominator;
        this.str = str;
        this.printFunc = printFunc;
        this.inBytes = inBytes;
        // Allocated here so the C library can write into it directly
        this.outBytes = Buffer.alloc(inBytes.length);
    }
}

function nodejsPrint(argString: string): void {
    console.log(argString);
}

let frac1 = new Fraction(10, 13, "Hello", nodejsPrint, Buffer.from("somedata"));
const frac2 = new Fraction(9, 17, "World!", nodejsPrint, Buffer.from("somemoredata"));
const retval = nodejs_ffi.nodejs_fraction_multiply(frac1, frac2);
console.log(`10/13 * 9/17 = ${frac1.numerator}/${frac1.denominator}`);
console.log(`b'somedata' XOR 0x5c = 0x${frac1.outBytes.toString("hex")}`);
console.log(`b'somemoredata' XOR 0x5c = 0x${frac2.outBytes.toString("hex")}`);
console.log(`Error code = ${retval}`);
