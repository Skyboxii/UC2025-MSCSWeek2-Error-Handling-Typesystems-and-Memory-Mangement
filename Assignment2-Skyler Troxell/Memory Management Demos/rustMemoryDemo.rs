// Rust Memory Management: Ownership and Borrowing

use std::collections::HashMap;

// 1. Ownership Demonstration
fn demonstrate_ownership() {
    println!("=== Rust Ownership ===");
    
    // Ownership transfer (move semantics)
    let s1 = String::from("Hello");
    let s2 = s1; // s1 is moved to s2, s1 is no longer valid
    
    // println!("{}", s1); // Compile error: value borrowed after move
    println!("s2 owns the string: {}", s2);
    
    // Copy types (stack-allocated)
    let x = 5;
    let y = x; // x is copied, both x and y are valid
    println!("x = {}, y = {}", x, y);
}


// 2. Borrowing and References
fn demonstrate_borrowing() {
    println!("\n=== Borrowing and References ===");
    
    let s1 = String::from("Rust");
    
    // Immutable borrow
    let len = calculate_length(&s1);
    println!("The length of '{}' is {}", s1, len);
    
    // Mutable borrow
    let mut s2 = String::from("Hello");
    change_string(&mut s2);
    println!("After modification: {}", s2);
    
    // Multiple immutable borrows are allowed
    let r1 = &s1;
    let r2 = &s1;
    println!("r1: {}, r2: {}", r1, r2);
    
    // But cannot have mutable and immutable borrows simultaneously
    // let r3 = &s1;
    // let r4 = &mut s1; // Compile error!
}

fn calculate_length(s: &String) -> usize {
    s.len()
} // s goes out of scope, but does not drop the data (not owner)

fn change_string(s: &mut String) {
    s.push_str(", World!");
}


// 3. Heap Allocation with Box
fn demonstrate_box() {
    println!("\n=== Box (Heap Allocation) ===");
    
    // Box allocates on heap and provides ownership
    let b = Box::new(5);
    println!("Boxed value: {}", b);
    
    // Recursive data structure using Box
    #[derive(Debug)]
    enum List {
        Cons(i32, Box<List>),
        Nil,
    }
    
    // Use the enum variants directly
    let list = List::Cons(1, Box::new(List::Cons(2, Box::new(List::Cons(3, Box::new(List::Nil))))));
    println!("Linked list: {:?}", list);
    
} // Box is automatically deallocated when it goes out of scope


// 4. Reference Counting with Rc
use std::rc::Rc;

fn demonstrate_rc() {
    println!("\n=== Rc (Reference Counting) ===");
    
    let value = Rc::new(String::from("Shared data"));
    println!("Initial reference count: {}", Rc::strong_count(&value));
    
    {
        let value2 = Rc::clone(&value);
        let value3 = Rc::clone(&value);
        println!("Reference count inside scope: {}", Rc::strong_count(&value));
        println!("Value2: {}, Value3: {}", value2, value3);
    } // value2 and value3 go out of scope
    
    println!("Reference count after scope: {}", Rc::strong_count(&value));
} // value dropped when count reaches 0


// 5. Memory Leak Prevention
fn demonstrate_no_memory_leaks() {
    println!("\n=== Memory Leak Prevention ===");
    
    // Large allocation
    {
        let large_vec: Vec<i32> = vec![0; 1_000_000];
        println!("Allocated {} elements", large_vec.len());
    } // Automatically freed here
    
    println!("Memory freed automatically");
    
    // Custom struct with automatic cleanup
    struct Resource {
        name: String,
    }
    
    impl Drop for Resource {
        fn drop(&mut self) {
            println!("Cleaning up resource: {}", self.name);
        }
    }
    
    {
        let _r1 = Resource { name: String::from("Database Connection") };
        let _r2 = Resource { name: String::from("File Handle") };
    } // Drop called automatically
    
    println!("Resources cleaned up");
}


// 6. Preventing Dangling References
fn demonstrate_lifetime() {
    println!("\n=== Lifetime Annotations ===");
    
    let string1 = String::from("long string");
    let result;
    
    {
        let string2 = String::from("short");
        result = longest(&string1, &string2);
        println!("Longest string (inside scope): {}", result);
    } // string2 dropped here
    
    // This would be a compile error if result referenced string2:
    // println!("Longest string: {}", result);
    
    // Rust prevents dangling references at compile time!
}

fn longest<'a>(x: &'a str, y: &'a str) -> &'a str {
    if x.len() > y.len() {
        x
    } else {
        y
    }
}


// 7. Interior Mutability with RefCell
use std::cell::RefCell;

fn demonstrate_refcell() {
    println!("\n=== RefCell (Interior Mutability) ===");
    
    let value = RefCell::new(5);
    
    println!("Initial value: {}", value.borrow());
    
    *value.borrow_mut() += 10;
    
    println!("After mutation: {}", value.borrow());
    
    // Runtime borrow checking
    let mut_ref = value.borrow_mut();
    // let another_ref = value.borrow(); // Would panic at runtime!
    drop(mut_ref);
}


// 8. Practical Example: Custom Data Structure
struct MemoryTracker {
    allocations: HashMap<String, usize>,
}

impl MemoryTracker {
    fn new() -> Self {
        MemoryTracker {
            allocations: HashMap::new(),
        }
    }
    
    fn allocate(&mut self, name: String, size: usize) {
        self.allocations.insert(name, size);
        println!("Allocated {} bytes for '{}'", size, 
                 self.allocations.keys().last().unwrap());
    }
    
    fn deallocate(&mut self, name: &str) {
        if let Some(size) = self.allocations.remove(name) {
            println!("Deallocated {} bytes from '{}'", size, name);
        }
    }
    
    fn total_memory(&self) -> usize {
        self.allocations.values().sum()
    }
}

fn demonstrate_tracker() {
    println!("\n=== Memory Tracker Example ===");
    
    let mut tracker = MemoryTracker::new();
    
    tracker.allocate("Buffer1".to_string(), 1024);
    tracker.allocate("Buffer2".to_string(), 2048);
    tracker.allocate("Buffer3".to_string(), 512);
    
    println!("Total memory allocated: {} bytes", tracker.total_memory());
    
    tracker.deallocate("Buffer2");
    
    println!("Total memory after deallocation: {} bytes", tracker.total_memory());
}


fn main() {
    demonstrate_ownership();
    demonstrate_borrowing();
    demonstrate_box();
    demonstrate_rc();
    demonstrate_no_memory_leaks();
    demonstrate_lifetime();
    demonstrate_refcell();
    demonstrate_tracker();
    
    println!("\n=== Key Rust Features ===");
    println!("1. Ownership prevents double-free and use-after-free");
    println!("2. Borrowing rules prevent data races at compile time");
    println!("3. Lifetimes ensure references are always valid");
    println!("4. No garbage collector - zero-cost abstractions");
    println!("5. Memory safety without runtime overhead");
}