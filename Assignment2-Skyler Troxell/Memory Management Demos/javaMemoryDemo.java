// Java Memory Management: Garbage Collection

import java.util.*;
import java.lang.ref.*;

public class Main {
    
    // 1. Object Creation and Heap Allocation
    static class Person {
        private String name;
        private int age;
        private static int instanceCount = 0;
        
        public Person(String name, int age) {
            this.name = name;
            this.age = age;
            instanceCount++;
            System.out.println("Created Person: " + name + " (Total: " + instanceCount + ")");
        }
        
        @Override
        protected void finalize() throws Throwable {
            // Called by GC before object is collected
            // Note: finalize() is deprecated in Java 9+
            instanceCount--;
            System.out.println("Finalizing Person: " + name + " (Remaining: " + instanceCount + ")");
            super.finalize();
        }
        
        @Override
        public String toString() {
            return name + " (" + age + ")";
        }
    }
    
    
    // 2. Demonstrate Garbage Collection
    public static void demonstrateGC() {
        System.out.println("=== Garbage Collection ===");
        
        // Create objects
        Person p1 = new Person("Alice", 30);
        Person p2 = new Person("Bob", 25);
        Person p3 = new Person("Charlie", 35);
        
        // Remove references
        p1 = null;
        p2 = null;
        
        // Suggest garbage collection (not guaranteed to run immediately)
        System.out.println("\nRequesting garbage collection...");
        System.gc();
        
        try {
            Thread.sleep(100); // Give GC time to run
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
        
        System.out.println("p3 still referenced: " + p3);
    }
    
    
    // 3. Memory Leaks in Java
    static class MemoryLeakExample {
        private static List<byte[]> leakList = new ArrayList<>();
        
        public static void causeMemoryLeak() {
            System.out.println("\n=== Potential Memory Leak ===");
            
            // Continuously add large objects without clearing
            for (int i = 0; i < 10; i++) {
                byte[] data = new byte[1024 * 1024]; // 1 MB
                leakList.add(data);
                System.out.println("Added 1 MB to static list. Total: " + (i + 1) + " MB");
            }
            
            // These objects won't be GC'd because static reference persists
            System.out.println("Memory leak: " + leakList.size() + " arrays in static list");
        }
        
        public static void clearLeak() {
            leakList.clear();
            System.out.println("Cleared leak list - memory can now be reclaimed");
        }
    }
    
    
    // 4. Reference Types
    public static void demonstrateReferences() {
        System.out.println("\n=== Reference Types ===");
        
        // Strong reference (default)
        Person strongRef = new Person("Strong", 40);
        System.out.println("Strong reference: " + strongRef);
        
        // Weak reference
        WeakReference<Person> weakRef = new WeakReference<>(new Person("Weak", 45));
        System.out.println("Weak reference before GC: " + weakRef.get());
        
        System.gc();
        try {
            Thread.sleep(100);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
        
        System.out.println("Weak reference after GC: " + weakRef.get());
        
        // Soft reference (GC'd only when memory is needed)
        SoftReference<byte[]> softRef = new SoftReference<>(new byte[1024]);
        System.out.println("Soft reference: " + (softRef.get() != null ? "Available" : "Collected"));
    }
    
    
    // 5. Try-with-Resources (Automatic Resource Management)
    static class CustomResource implements AutoCloseable {
        private String name;
        
        public CustomResource(String name) {
            this.name = name;
            System.out.println("Opening resource: " + name);
        }
        
        public void use() {
            System.out.println("Using resource: " + name);
        }
        
        @Override
        public void close() {
            System.out.println("Closing resource: " + name);
        }
    }
    
    public static void demonstrateTryWithResources() {
        System.out.println("\n=== Try-with-Resources ===");
        
        try (CustomResource r1 = new CustomResource("Database");
             CustomResource r2 = new CustomResource("File")) {
            
            r1.use();
            r2.use();
            
        } // Resources automatically closed here
        
        System.out.println("Resources automatically cleaned up");
    }
    
    
    // 6. Memory Pool Demonstration
    static class ObjectPool<T> {
        private Queue<T> pool;
        private int maxSize;
        
        public ObjectPool(int maxSize) {
            this.pool = new LinkedList<>();
            this.maxSize = maxSize;
        }
        
        public void returnObject(T obj) {
            if (pool.size() < maxSize) {
                pool.offer(obj);
            }
        }
        
        public T borrowObject() {
            return pool.poll();
        }
        
        public int size() {
            return pool.size();
        }
    }
    
    public static void demonstrateObjectPool() {
        System.out.println("\n=== Object Pooling ===");
        
        ObjectPool<StringBuilder> pool = new ObjectPool<>(5);
        
        // Pre-populate pool
        for (int i = 0; i < 3; i++) {
            pool.returnObject(new StringBuilder());
        }
        System.out.println("Pool initialized with " + pool.size() + " objects");
        
        // Borrow and return
        StringBuilder sb = pool.borrowObject();
        if (sb != null) {
            sb.append("Reused object");
            System.out.println("Borrowed from pool: " + sb);
            pool.returnObject(sb);
        }
        
        System.out.println("Pool size after return: " + pool.size());
    }
    
    
    // 7. Memory Usage Monitoring
    public static void demonstrateMemoryMonitoring() {
        System.out.println("\n=== Memory Monitoring ===");
        
        Runtime runtime = Runtime.getRuntime();
        
        // Memory before allocation
        long beforeMemory = runtime.totalMemory() - runtime.freeMemory();
        System.out.println("Memory before allocation: " + (beforeMemory / 1024) + " KB");
        
        // Allocate large array
        List<byte[]> arrays = new ArrayList<>();
        for (int i = 0; i < 50; i++) {
            arrays.add(new byte[1024 * 1024]); // 1 MB each
        }
        
        // Memory after allocation
        long afterMemory = runtime.totalMemory() - runtime.freeMemory();
        System.out.println("Memory after allocation: " + (afterMemory / 1024) + " KB");
        System.out.println("Memory used: " + ((afterMemory - beforeMemory) / 1024) + " KB");
        
        // Clear references
        arrays.clear();
        System.gc();
        
        try {
            Thread.sleep(100);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
        
        long afterGC = runtime.totalMemory() - runtime.freeMemory();
        System.out.println("Memory after GC: " + (afterGC / 1024) + " KB");
        
        System.out.println("\nHeap Statistics:");
        System.out.println("Max memory: " + (runtime.maxMemory() / 1024 / 1024) + " MB");
        System.out.println("Total memory: " + (runtime.totalMemory() / 1024 / 1024) + " MB");
        System.out.println("Free memory: " + (runtime.freeMemory() / 1024 / 1024) + " MB");
    }
    
    
    // 8. String Pool (Special memory management)
    public static void demonstrateStringPool() {
        System.out.println("\n=== String Pool ===");
        
        String s1 = "Hello"; // String literal - in pool
        String s2 = "Hello"; // Same literal - references same object
        String s3 = new String("Hello"); // New object on heap
        String s4 = s3.intern(); // Returns pooled reference
        
        System.out.println("s1 == s2: " + (s1 == s2)); // true (same reference)
        System.out.println("s1 == s3: " + (s1 == s3)); // false (different objects)
        System.out.println("s1 == s4: " + (s1 == s4)); // true (s4 interned to pool)
        
        System.out.println("String pooling reduces memory for literals");
    }
    
    
    public static void main(String[] args) {
        System.out.println("Java Memory Management Demonstration\n");
        
        demonstrateGC();
        MemoryLeakExample.causeMemoryLeak();
        MemoryLeakExample.clearLeak();
        demonstrateReferences();
        demonstrateTryWithResources();
        demonstrateObjectPool();
        demonstrateMemoryMonitoring();
        demonstrateStringPool();
        
        System.out.println("\n=== Key Java Memory Features ===");
        System.out.println("1. Automatic garbage collection (generational GC)");
        System.out.println("2. Different reference types (Strong, Weak, Soft, Phantom)");
        System.out.println("3. Try-with-resources for automatic cleanup");
        System.out.println("4. String pool for memory optimization");
        System.out.println("5. No manual memory deallocation needed");
        System.out.println("6. Potential for memory leaks with static references");
    }
}