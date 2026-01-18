// JavaScript Type System and Closure Demonstration

// 1. Type System Demo - Dynamic Typing
function demonstrateDynamicTyping() {
    console.log("=== JavaScript Dynamic Typing ===");
    
    // Variable can change types
    let value = 42;
    console.log(`Integer: ${value}, Type: ${typeof value}`);
    
    value = "Hello";
    console.log(`String: ${value}, Type: ${typeof value}`);
    
    value = [1, 2, 3];
    console.log(`Array: ${value}, Type: ${typeof value}`); // Note: arrays are "object"
    
    // Type coercion example (unique to JavaScript)
    console.log("\nType Coercion:");
    console.log(`"5" + 3 = ${"5" + 3}`);  // String concatenation
    console.log(`"5" - 3 = ${"5" - 3}`);  // Numeric subtraction
    console.log(`true + 1 = ${true + 1}`); // Boolean to number
}


// 2. Scope and Closure Demo
function createCounter(start = 0) {
    let count = start;
    
    // Return object with methods (closure)
    return {
        increment: function() {
            count++;
            return count;
        },
        decrement: function() {
            count--;
            return count;
        },
        getCount: function() {
            return count;
        }
    };
}


function demonstrateClosures() {
    console.log("\n=== JavaScript Closures ===");
    
    const counter1 = createCounter(0);
    const counter2 = createCounter(100);
    
    console.log(`Counter 1: ${counter1.increment()}, ${counter1.increment()}, ${counter1.increment()}`);
    console.log(`Counter 2: ${counter2.increment()}, ${counter2.increment()}`);
    console.log(`Counter 1 current: ${counter1.getCount()}`);
    console.log(`Counter 2 current: ${counter2.getCount()}`);
    
    // Demonstrate var vs let scoping
    console.log("\nvar vs let scoping:");
    for (var i = 0; i < 3; i++) {
        // var is function-scoped
    }
    console.log(`var i after loop: ${i}`); // i is still accessible
    
    for (let j = 0; j < 3; j++) {
        // let is block-scoped
    }
    // console.log(j); // This would cause ReferenceError
    console.log("let j is not accessible outside loop");
}


// 3. First-class Functions and Callbacks
function demonstrateFirstClassFunctions() {
    console.log("\n=== First-class Functions ===");
    
    const numbers = [1, 2, 3, 4, 5];
    
    // Higher-order functions
    const doubled = numbers.map(x => x * 2);
    console.log(`Doubled: ${doubled}`);
    
    const evens = numbers.filter(x => x % 2 === 0);
    console.log(`Evens: ${evens}`);
    
    const sum = numbers.reduce((acc, x) => acc + x, 0);
    console.log(`Sum: ${sum}`);
    
    // Function composition
    const compose = (f, g) => x => f(g(x));
    const double = x => x * 2;
    const addTen = x => x + 10;
    const doubleThenAddTen = compose(addTen, double);
    
    console.log(`Composed function(5): ${doubleThenAddTen(5)}`);
}


// 4. Prototypal Inheritance
function demonstratePrototypes() {
    console.log("\n=== Prototypal Inheritance ===");
    
    // Constructor function
    function Animal(name) {
        this.name = name;
    }
    
    Animal.prototype.speak = function() {
        return `${this.name} makes a sound`;
    };
    
    function Dog(name, breed) {
        Animal.call(this, name);
        this.breed = breed;
    }
    
    // Set up inheritance
    Dog.prototype = Object.create(Animal.prototype);
    Dog.prototype.constructor = Dog;
    
    Dog.prototype.speak = function() {
        return `${this.name} barks`;
    };
    
    const dog = new Dog("Rex", "German Shepherd");
    console.log(dog.speak());
    console.log(`Breed: ${dog.breed}`);
}


// 5. Async and Promises (JavaScript-specific feature)
async function demonstrateAsync() {
    console.log("\n=== Async/Await ===");
    
    const delay = ms => new Promise(resolve => setTimeout(resolve, ms));
    
    console.log("Starting async operation...");
    await delay(100);
    console.log("Async operation completed!");
    
    // Promise chaining
    Promise.resolve(5)
        .then(x => x * 2)
        .then(x => x + 3)
        .then(result => console.log(`Promise chain result: ${result}`));
}


// Run all demonstrations
async function main() {
    demonstrateDynamicTyping();
    demonstrateClosures();
    demonstrateFirstClassFunctions();
    demonstratePrototypes();
    await demonstrateAsync();
}

main();