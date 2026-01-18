 #Python Type System and Closure Demonstration

# 1. Type System Demo - Dynamic Typing
def demonstrate_dynamic_typing():
    print("=== Python Dynamic Typing ===")
    
    # Variable can change types
    value = 42
    print(f"Integer: {value}, Type: {type(value)}")
    
    value = "Hello"
    print(f"String: {value}, Type: {type(value)}")
    
    value = [1, 2, 3]
    print(f"List: {value}, Type: {type(value)}")
    
    # Duck typing example
    def process_data(data):
        return data * 2
    
    print(f"Process integer: {process_data(5)}")
    print(f"Process string: {process_data('Hi ')}")
    print(f"Process list: {process_data([1, 2])}")


# 2. Scope and Closure Demo
def create_counter(start=0):
    """Creates a closure with encapsulated state"""
    count = start
    
    def increment():
        nonlocal count  # Access outer scope variable
        count += 1
        return count
    
    def get_count():
        return count
    
    return increment, get_count


def demonstrate_closures():
    print("\n=== Python Closures ===")
    
    # Create multiple independent counters
    inc1, get1 = create_counter(0)
    inc2, get2 = create_counter(100)
    
    print(f"Counter 1: {inc1()}, {inc1()}, {inc1()}")
    print(f"Counter 2: {inc2()}, {inc2()}")
    print(f"Counter 1 current: {get1()}")
    print(f"Counter 2 current: {get2()}")


# 3. First-class Functions
def demonstrate_first_class_functions():
    print("\n=== First-class Functions ===")
    
    def apply_operation(func, x, y):
        return func(x, y)
    
    add = lambda a, b: a + b
    multiply = lambda a, b: a * b
    
    print(f"Apply add: {apply_operation(add, 5, 3)}")
    print(f"Apply multiply: {apply_operation(multiply, 5, 3)}")
    
    # Store functions in data structures
    operations = {
        'add': add,
        'multiply': multiply,
        'subtract': lambda a, b: a - b
    }
    
    print(f"From dict: {operations['subtract'](10, 4)}")


# 4. Memory and Reference Behavior
def demonstrate_references():
    print("\n=== Reference Behavior ===")
    
    # Immutable types
    a = [1, 2, 3]
    b = a  # b references same list as a
    b.append(4)
    print(f"List a: {a}")  # Shows [1, 2, 3, 4]
    print(f"List b: {b}")  # Shows [1, 2, 3, 4]
    
    # Integers are immutable
    x = 10
    y = x
    y += 5
    print(f"Integer x: {x}")  # Still 10
    print(f"Integer y: {y}")  # 15


if __name__ == "__main__":
    demonstrate_dynamic_typing()
    demonstrate_closures()
    demonstrate_first_class_functions()
    demonstrate_references()