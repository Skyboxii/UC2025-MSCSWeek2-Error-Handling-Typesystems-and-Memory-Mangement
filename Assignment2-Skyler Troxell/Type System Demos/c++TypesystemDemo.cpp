// C++ Type System and Scope Demonstration
#include <iostream>
#include <vector>
#include <functional>
#include <memory>
#include <string>

using namespace std;

// 1. Static Type System Demo
void demonstrateStaticTyping() {
    cout << "=== C++ Static Typing ===" << endl;
    
    // Type must be declared and cannot change
    int intValue = 42;
    string strValue = "Hello";
    vector<int> vecValue = {1, 2, 3};
    
    cout << "Integer: " << intValue << endl;
    cout << "String: " << strValue << endl;
    cout << "Vector size: " << vecValue.size() << endl;
    
    // intValue = "String"; // Compilation error - type mismatch
    
    // Type inference with auto (C++11)
    auto inferredInt = 100;      // int
    auto inferredDouble = 3.14;  // double
    auto inferredString = "Text"; // const char*
    
    cout << "Auto inferred types work at compile time" << endl;
    
    // Template for generic programming
    auto maximum = [](auto a, auto b) { return (a > b) ? a : b; };
    cout << "Max of 5 and 10: " << maximum(5, 10) << endl;
    cout << "Max of 3.5 and 2.1: " << maximum(3.5, 2.1) << endl;
}


// 2. Scope and Lifetime Demo
class Counter {
private:
    int count;
    
public:
    Counter(int start = 0) : count(start) {
        cout << "Counter created with value: " << count << endl;
    }
    
    ~Counter() {
        cout << "Counter destroyed with value: " << count << endl;
    }
    
    void increment() { count++; }
    int getCount() const { return count; }
};


void demonstrateScopes() {
    cout << "\n=== C++ Scopes and Lifetime ===" << endl;
    
    {
        Counter c1(0);
        c1.increment();
        c1.increment();
        cout << "c1 count: " << c1.getCount() << endl;
    } // c1 destroyed here (RAII - Resource Acquisition Is Initialization)
    
    cout << "c1 is now out of scope" << endl;
    
    // Stack vs Heap allocation
    Counter stackCounter(10);  // Automatically destroyed
    Counter* heapCounter = new Counter(20); // Must manually delete
    
    cout << "Stack counter: " << stackCounter.getCount() << endl;
    cout << "Heap counter: " << heapCounter->getCount() << endl;
    
    delete heapCounter; // Manual memory management
}


// 3. Closures with Lambda Functions (C++11)
function<int()> createCounter(int start = 0) {
    // Capture by value [=] or by reference [&]
    return [count = start]() mutable {
        return ++count;
    };
}


void demonstrateLambdas() {
    cout << "\n=== C++ Lambda Closures ===" << endl;
    
    auto counter1 = createCounter(0);
    auto counter2 = createCounter(100);
    
    cout << "Counter 1: " << counter1() << ", " << counter1() << ", " << counter1() << endl;
    cout << "Counter 2: " << counter2() << ", " << counter2() << endl;
    
    // Capture modes
    int x = 10;
    
    auto captureByValue = [x]() { return x * 2; };
    auto captureByRef = [&x]() { return x * 2; };
    
    cout << "Captured by value: " << captureByValue() << endl;
    cout << "Captured by ref: " << captureByRef() << endl;
    
    x = 20;
    cout << "After x changed to 20:" << endl;
    cout << "By value (unchanged): " << captureByValue() << endl;
    cout << "By ref (changed): " << captureByRef() << endl;
}


// 4. Templates and Generic Programming
template<typename T>
class Container {
private:
    T value;
    
public:
    Container(T val) : value(val) {}
    
    T getValue() const { return value; }
    
    void setValue(T val) { value = val; }
};


void demonstrateTemplates() {
    cout << "\n=== C++ Templates ===" << endl;
    
    Container<int> intContainer(42);
    Container<string> strContainer("Hello");
    Container<double> doubleContainer(3.14);
    
    cout << "Int container: " << intContainer.getValue() << endl;
    cout << "String container: " << strContainer.getValue() << endl;
    cout << "Double container: " << doubleContainer.getValue() << endl;
}


// 5. Smart Pointers (Modern C++ Memory Management)
void demonstrateSmartPointers() {
    cout << "\n=== Smart Pointers ===" << endl;
    
    // unique_ptr - exclusive ownership
    {
        unique_ptr<Counter> uniqueCounter = make_unique<Counter>(50);
        uniqueCounter->increment();
        cout << "Unique counter: " << uniqueCounter->getCount() << endl;
    } // Automatically deleted when out of scope
    
    cout << "unique_ptr cleaned up automatically" << endl;
    
    // shared_ptr - shared ownership
    shared_ptr<Counter> shared1 = make_shared<Counter>(75);
    {
        shared_ptr<Counter> shared2 = shared1; // Reference count = 2
        cout << "Shared counter: " << shared2->getCount() << endl;
        cout << "Reference count: " << shared1.use_count() << endl;
    } // shared2 destroyed, but object remains (count = 1)
    
    cout << "Reference count after scope: " << shared1.use_count() << endl;
}


// 6. Function Objects (Functors)
class Multiplier {
private:
    int factor;
    
public:
    Multiplier(int f) : factor(f) {}
    
    int operator()(int x) const {
        return x * factor;
    }
};


void demonstrateFunctors() {
    cout << "\n=== Functors ===" << endl;
    
    Multiplier times3(3);
    Multiplier times5(5);
    
    cout << "3 * 10 = " << times3(10) << endl;
    cout << "5 * 10 = " << times5(10) << endl;
    
    vector<int> numbers = {1, 2, 3, 4, 5};
    
    // Using functor with algorithms
    cout << "Original: ";
    for (int n : numbers) cout << n << " ";
    cout << endl;
}


int main() {
    demonstrateStaticTyping();
    demonstrateScopes();
    demonstrateLambdas();
    demonstrateTemplates();
    demonstrateSmartPointers();
    demonstrateFunctors();
    
    return 0;
}