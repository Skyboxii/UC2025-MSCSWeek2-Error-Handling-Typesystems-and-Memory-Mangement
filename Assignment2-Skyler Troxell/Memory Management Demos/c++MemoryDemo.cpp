// C++ Memory Management: Manual and Smart Pointers

#include <iostream>
#include <memory>
#include <vector>
#include <cstring>

using namespace std;

// 1. Stack vs Heap Allocation
void demonstrateStackVsHeap() {
    cout << "=== Stack vs Heap Allocation ===" << endl;
    
    // Stack allocation - automatic cleanup
    int stackVar = 42;
    cout << "Stack variable: " << stackVar << " at " << &stackVar << endl;
    
    // Heap allocation - manual cleanup required
    int* heapVar = new int(100);
    cout << "Heap variable: " << *heapVar << " at " << heapVar << endl;
    
    delete heapVar; // Must manually free
    cout << "Heap memory freed" << endl;
    
    // Array allocation
    int* heapArray = new int[5]{1, 2, 3, 4, 5};
    cout << "Heap array: ";
    for (int i = 0; i < 5; i++) {
        cout << heapArray[i] << " ";
    }
    cout << endl;
    
    delete[] heapArray; // Use delete[] for arrays
    cout << "Heap array freed" << endl;
}


// 2. RAII (Resource Acquisition Is Initialization)
class Resource {
private:
    char* data;
    size_t size;
    
public:
    Resource(size_t s) : size(s) {
        data = new char[size];
        cout << "Resource allocated: " << size << " bytes" << endl;
    }
    
    ~Resource() {
        delete[] data;
        cout << "Resource deallocated: " << size << " bytes" << endl;
    }
    
    // Prevent copying (Rule of Three)
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    
    // Enable moving (Rule of Five)
    Resource(Resource&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
        cout << "Resource moved" << endl;
    }
    
    void use() {
        cout << "Using resource of size: " << size << endl;
    }
};

void demonstrateRAII() {
    cout << "\n=== RAII Pattern ===" << endl;
    
    {
        Resource r(1024);
        r.use();
    } // Destructor automatically called here
    
    cout << "Resource cleaned up automatically" << endl;
}


// 3. Memory Leaks
void demonstrateMemoryLeak() {
    cout << "\n=== Memory Leak Example ===" << endl;
    
    // BAD: Memory leak
    for (int i = 0; i < 3; i++) {
        int* leak = new int[1000];
        cout << "Allocated 1000 ints (not freed) - LEAK!" << endl;
        // Missing delete[] - memory leaked
    }
    
    // GOOD: Proper cleanup
    for (int i = 0; i < 3; i++) {
        int* noLeak = new int[1000];
        delete[] noLeak;
        cout << "Allocated and freed 1000 ints - OK" << endl;
    }
}


// 4. Dangling Pointers
void demonstrateDanglingPointer() {
    cout << "\n=== Dangling Pointer Example ===" << endl;
    
    int* ptr = new int(42);
    cout << "Original value: " << *ptr << endl;
    
    delete ptr;
    cout << "Memory freed" << endl;
    
    // ptr is now dangling - pointing to freed memory
    // *ptr = 100; // DANGEROUS: undefined behavior
    // cout << *ptr; // May crash or show garbage
    
    ptr = nullptr; // GOOD: Set to nullptr after delete
    cout << "Pointer set to nullptr - safe" << endl;
}


// 5. Smart Pointers - unique_ptr
void demonstrateUniquePtr() {
    cout << "\n=== unique_ptr (Exclusive Ownership) ===" << endl;
    
    {
        unique_ptr<int> ptr1 = make_unique<int>(42);
        cout << "unique_ptr value: " << *ptr1 << endl;
        
        // Transfer ownership
        unique_ptr<int> ptr2 = move(ptr1);
        cout << "Ownership transferred" << endl;
        
        if (ptr1 == nullptr) {
            cout << "ptr1 is now nullptr" << endl;
        }
        
        cout << "ptr2 value: " << *ptr2 << endl;
    } // Automatically deleted here
    
    cout << "unique_ptr cleaned up automatically" << endl;
    
    // Array with unique_ptr
    unique_ptr<int[]> arr = make_unique<int[]>(5);
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;
    }
    cout << "Array values: ";
    for (int i = 0; i < 5; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}


// 6. Smart Pointers - shared_ptr
void demonstrateSharedPtr() {
    cout << "\n=== shared_ptr (Shared Ownership) ===" << endl;
    
    shared_ptr<Resource> shared1 = make_shared<Resource>(2048);
    cout << "Reference count: " << shared1.use_count() << endl;
    
    {
        shared_ptr<Resource> shared2 = shared1;
        cout << "Reference count (2 owners): " << shared1.use_count() << endl;
        
        shared_ptr<Resource> shared3 = shared1;
        cout << "Reference count (3 owners): " << shared1.use_count() << endl;
    } // shared2 and shared3 destroyed
    
    cout << "Reference count (1 owner): " << shared1.use_count() << endl;
} // Resource deleted when last shared_ptr destroyed


// 7. Smart Pointers - weak_ptr
void demonstrateWeakPtr() {
    cout << "\n=== weak_ptr (Non-owning Reference) ===" << endl;
    
    weak_ptr<int> weak;
    
    {
        shared_ptr<int> shared = make_shared<int>(100);
        weak = shared;
        
        cout << "shared use_count: " << shared.use_count() << endl;
        cout << "weak expired: " << (weak.expired() ? "yes" : "no") << endl;
        
        if (auto locked = weak.lock()) {
            cout << "Locked weak_ptr value: " << *locked << endl;
        }
    } // shared destroyed
    
    cout << "weak expired: " << (weak.expired() ? "yes" : "no") << endl;
}


// 8. Circular Reference Problem and Solution
class Node {
public:
    int value;
    shared_ptr<Node> next;  // Strong reference
    weak_ptr<Node> prev;    // Weak reference to break cycle
    
    Node(int v) : value(v) {
        cout << "Node created: " << value << endl;
    }
    
    ~Node() {
        cout << "Node destroyed: " << value << endl;
    }
};

void demonstrateCircularReference() {
    cout << "\n=== Circular Reference ===" << endl;
    
    shared_ptr<Node> node1 = make_shared<Node>(1);
    shared_ptr<Node> node2 = make_shared<Node>(2);
    
    node1->next = node2;
    node2->prev = node1;  // weak_ptr breaks the cycle
    
    cout << "Nodes created with weak_ptr to prevent leak" << endl;
} // Both nodes properly destroyed


// 9. Custom Deleter
void customDeleter(int* p) {
    cout << "Custom deleter called for: " << *p << endl;
    delete p;
}

void demonstrateCustomDeleter() {
    cout << "\n=== Custom Deleter ===" << endl;
    
    shared_ptr<int> ptr(new int(42), customDeleter);
    cout << "shared_ptr with custom deleter created" << endl;
} // Custom deleter called automatically


// 10. Memory Pool
template<typename T>
class MemoryPool {
private:
    vector<T*> pool;
    size_t capacity;
    
public:
    MemoryPool(size_t cap) : capacity(cap) {
        cout << "Memory pool created with capacity: " << capacity << endl;
    }
    
    ~MemoryPool() {
        for (T* ptr : pool) {
            delete ptr;
        }
        cout << "Memory pool destroyed, freed " << pool.size() << " objects" << endl;
    }
    
    T* acquire() {
        if (!pool.empty()) {
            T* obj = pool.back();
            pool.pop_back();
            return obj;
        }
        return new T();
    }
    
    void release(T* obj) {
        if (pool.size() < capacity) {
            pool.push_back(obj);
        } else {
            delete obj;
        }
    }
    
    size_t size() const { return pool.size(); }
};

void demonstrateMemoryPool() {
    cout << "\n=== Memory Pool ===" << endl;
    
    MemoryPool<int> pool(5);
    
    int* obj1 = pool.acquire();
    *obj1 = 100;
    cout << "Acquired object: " << *obj1 << endl;
    
    pool.release(obj1);
    cout << "Released object back to pool. Pool size: " << pool.size() << endl;
    
    int* obj2 = pool.acquire();
    cout << "Reused object from pool: " << *obj2 << endl;
    pool.release(obj2);
}


// 11. Placement New
void demonstratePlacementNew() {
    cout << "\n=== Placement New ===" << endl;
    
    char buffer[sizeof(Resource)];
    cout << "Buffer allocated at: " << (void*)buffer << endl;
    
    // Construct object in pre-allocated memory
    Resource* r = new (buffer) Resource(512);
    r->use();
    
    // Must manually call destructor
    r->~Resource();
    cout << "Destructor called manually" << endl;
    
    // No delete needed - memory is on stack
}


// 12. Memory Alignment
struct alignas(16) AlignedData {
    int x;
    int y;
};

void demonstrateAlignment() {
    cout << "\n=== Memory Alignment ===" << endl;
    
    AlignedData data;
    cout << "Size of AlignedData: " << sizeof(AlignedData) << " bytes" << endl;
    cout << "Address (should be 16-byte aligned): " << &data << endl;
    cout << "Alignment: " << alignof(AlignedData) << " bytes" << endl;
}


int main() {
    cout << "C++ Memory Management Demonstration\n" << endl;
    
    demonstrateStackVsHeap();
    demonstrateRAII();
    demonstrateMemoryLeak();
    demonstrateDanglingPointer();
    demonstrateUniquePtr();
    demonstrateSharedPtr();
    demonstrateWeakPtr();
    demonstrateCircularReference();
    demonstrateCustomDeleter();
    demonstrateMemoryPool();
    demonstratePlacementNew();
    demonstrateAlignment();
    
    cout << "\n=== Key C++ Memory Features ===" << endl;
    cout << "1. Manual memory management with new/delete" << endl;
    cout << "2. RAII for automatic resource cleanup" << endl;
    cout << "3. Smart pointers (unique_ptr, shared_ptr, weak_ptr)" << endl;
    cout << "4. Deterministic destructors" << endl;
    cout << "5. Potential for memory leaks and dangling pointers" << endl;
    cout << "6. Fine-grained control over memory allocation" << endl;
    cout << "7. Zero-overhead abstractions" << endl;
    
    return 0;
}