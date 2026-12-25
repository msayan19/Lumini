
<p align="center">
  <img src="images/lumini_trans.png" alt="256x256" width="256" height="256">
</p>   

<h1 align="center"> Lumini Programming Language </h1>

Lumini is a procedural, minimal, and approachable general-purpose programming language offering zero-cost, high-level abstractions alongside low-level control. Built for memory safety, predictable error handling, and raw speed, Lumini is designed to feel instantly familiar to developers coming from C, C++, Rust, Python, Ruby, and Lua while remaining accessible to beginners.

### Key Highlights
* **Multi-Target Execution:** Run code instantly via the **Bytecode VM** (with interactive **REPL** and **Debug Mode**) or compile Ahead-of-Time (AOT) to **Assembly** and standalone **Machine Binaries**.
* **Zero-Cost Abstractions & Low-Level Control:** Write clean, expressive code without sacrificing bare-metal performance.
* **Safety & Reliability:** Engineered around strong memory safety guarantees and explicit, ergonomic error handling.

### Contributing & License
We welcome contributions from developers of all backgrounds to help evolve Lumini from an early prototype into a robust, production-ready toolchain. The language, standard library, and tooling are open-source under the **Apache 2.0 License**.


> [!WARNING]
> Lumini is currently an early-stage prototype. Syntax, internals, and APIs are subject to rapid change.

## Example
### Hello World
```
import std
fn main():
    std.print("Hello")
end
```

### Calculator
```
import std, math    // import standard library & math library

fn main():
    std.println("---- Calculator ----")

    var a: int, b: int, op: char
    var result: int, input: string

    while(true):
        std.inputln("{input}")      // input whole line

        if(input == "exit"):
            exit()
        end

        std.strscan(input, "{a} {op} {b}")
        if(op == '/' && b == 0):
            error("Error: Division by zero")    // quit program
        end

        result = fn switch(op):
            case '+': return a + b; end
            case '-': return a - b; end
            case '*': return a * b; end
            case '/': return a / b; end
            case '%': return a % b; end
            case '^': return math.power(a, b); end
        end

        std.println("Result: {result}")
    end
end

```

