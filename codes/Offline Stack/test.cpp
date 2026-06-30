#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include "stack.h"

/**
 * A test case structure to hold test metadata and function
 */
struct TestCase {
    std::string name;           // name of the test operation
    std::function<bool(Stack*)> test_func;          // a function to complete the test operation
    
    // constructor : 
    TestCase(const std::string& name, std::function<bool(Stack*)> func) 
        : name(name), test_func(func) {}
};

/**
 * Tester class that manages test registration and execution
 */
class StackTester {
private:
    std::vector<TestCase> test_cases;       // list of all registered tests 
    std::vector<Stack*> stacks;             // list of all registered stack implementations (arrayStack, listStack)
    int passed_tests = 0;
    int total_tests = 0;

public:
    /**
     * Add a stack implementation to be tested
     */
    void add_stack(Stack* stack) {          // Add a stack implementation (object of ArrayStack or ListStack) to be tested
        stacks.push_back(stack);
    }
    
    /**
     * Register a test case
     */
    void register_test(const std::string& name, std::function<bool(Stack*)> test_func) {   // Add a new test case (by name and test function)
        test_cases.push_back(TestCase(name, test_func));
    }
    
    /**
     * Get the implementation type name of a stack
     * Uses dynamic_cast to check the type of the stack and returns "ArrayStack", "ListStack", or "Unknown Stack".
     */
    static std::string get_stack_type(Stack* stack) {
        if (dynamic_cast<ArrayStack*>(stack)) {
            return "ArrayStack";
        } else if (dynamic_cast<ListStack*>(stack)) {
            return "ListStack";
        } else {
            return "Unknown Stack";
        }
    }
    
    /**
     * Run a single test on a specific stack implementation
     */
    bool run_test(const TestCase& test, Stack* stack) {         // Runs one test case on one stack
        std::string stack_type = get_stack_type(stack);
        std::cout << "  " << stack_type << " - " << test.name << ": ";
        
        bool result = test.test_func(stack);
        
        if (result) {
            std::cout << "\033[32mPASSED\033[0m" << std::endl; // Green text
        } else {
            std::cout << "\033[31mFAILED\033[0m" << std::endl; // Red text
        }
        
        return result;
    }
    
    /**
     * Run all registered tests on all registered stack implementations
     */
    bool run_all_tests() {
        // Print header
        std::cout << "===== STACK IMPLEMENTATION TESTS =====" << std::endl;
        
        total_tests = 0;
        passed_tests = 0;
        
        // For each stack implementation
        for (auto stack : stacks) {
            std::string stack_type = get_stack_type(stack);
            std::cout << "\n----- " << stack_type << " Tests -----" << std::endl;
            
            // Run each test case
            for (const auto& test : test_cases) {
                total_tests++;
                if (run_test(test, stack)) {
                    passed_tests++;
                }
            }
        }
        
        // Print test summary
        std::cout << "\n===== TEST SUMMARY =====" << std::endl;
        std::cout << "Total tests: " << total_tests << std::endl;
        std::cout << "Passed: " << passed_tests << std::endl;
        std::cout << "Failed: " << (total_tests - passed_tests) << std::endl;
        
        if (passed_tests == total_tests) {
            std::cout << "All tests PASSED!" << std::endl;
        } else {
            std::cout << "Some tests FAILED!" << std::endl;
        }
        
        return passed_tests == total_tests;
    }
    
    /**
     * Cleanup allocated resources
     */
    void cleanup() {
        for (auto stack : stacks) {
            delete stack;
        }
        stacks.clear();
    }
};

/**
 * Individual test functions for each stack operation
 */

// Test for push method
bool test_push(Stack* stack) {
    stack->clear();
    stack->push(42);
    
    return stack->size() == 1 && stack->top() == 42;
}

// Test for pop method
bool test_pop(Stack* stack) {
    stack->clear();
    stack->push(10);
    stack->push(20);
    
    int popped = stack->pop();
    
    return popped == 20 && stack->size() == 1 && stack->top() == 10;
}

// Test for top method
bool test_top(Stack* stack) {
    stack->clear();
    stack->push(30);
    stack->push(40);
    
    int top_value = stack->top();
    
    // Ensure top doesn't modify the stack
    return top_value == 40 && stack->size() == 2;
}

// TODO: Implement test for the size method
bool test_size(Stack* stack) {
    // TODO: Implement this test case
    stack->clear(); 
    
    for (int i = 1; i <= 20; i++) stack->push (i*10);  
    if (stack->size() != 20 || stack->top() != 200) return false; 

    int popped; 
    for (int i = 0; i < 10; i++) popped = stack->pop(); 

    return stack->size() == 10 && stack->top() == 100 && popped == 110; 
}

// TODO: Implement test for the empty method
bool test_empty(Stack* stack) {
    // TODO: Implement this test case
    stack->clear(); 
    if (stack->empty() != true) return false; 

    stack->push(10); 
    stack->push(20); 
    if (stack->empty()) return false; 

    int popped = stack->pop(); 
    if (stack->empty() || popped != 20) return false; 

    popped = stack->pop(); 
    return stack->empty() && popped == 10; 
}

// TODO: Implement test for the clear method
bool test_clear(Stack* stack) {
    // TODO: Implement this test case
    stack->clear(); 
    stack->push(10); 
    if (stack->top() != 10 || stack->size() != 1) return false; 

    stack->clear(); 
    return stack->empty() && stack->size() == 0; 
}

// TODO: Implement test for multiple push/pop operations
bool test_multiple_push_pop(Stack* stack) {
    // TODO: Implement this test case to verify LIFO behavior with multiple elements
    stack->clear(); 
    
    for (int i = 0; i < 20; i++) {
        stack->push ((i+1)*10); 
    }
    if (stack->top() != 200 || stack->size() != 20) return false; 

    int popped;
    for (int i = 0; i < 10; i++) {
        popped = stack->pop(); 
    }
    if (popped != 110 || stack->top() != 100 || stack->size() != 10) return false; 

    return true; 
}

// TODO: Implement test for edge cases (empty stack operations)
bool test_empty_stack_operations(Stack* stack) {
    // TODO: Test behavior when popping or checking top of an empty stack
    stack->clear(); 
    int ret = stack->pop();         // ret = -1
    int top = stack->top();         // top = -1
    return ret == -1 && top == -1; 
}

// TODO: Implement test for ArrayStack resizing
bool test_array_resizing(Stack* stack) {
    // TODO: Test if ArrayStack properly resizes when capacity is reached
    
    // check the stack type first : 
    std::string stack_type = StackTester::get_stack_type (stack); 
    if (stack_type == "ListStack") return true; 

    stack->clear(); 
    int size = stack->size();          // size = 0
    if (size != 0) return false; 

    // push more than initial capacity (10)
    for (int i = 1; i <= 20; i++) {
        stack->push(i); 
    }

    size = stack->size();               // size = 20
    if (size != 20 || stack->top() != 20) return false; 

    // pop most of the items : 
    for (int i = 0; i < 18; i++) {
        stack->pop(); 
    }

    size = stack->size();               // size = 20 - 18 = 2
    if (size != 2 || stack->top() != 2) return false; 

    return true; 
}

// TODO: Implement test for large number of operations
bool test_stress(Stack* stack) {
    // TODO: Test stability with a large number of push and pop operations
    stack->clear(); 

    // push 1000 elements : 
    for (int i = 0; i < 1000; i++) {
        stack->push(i+1);  
    }
    if (stack->top() != 1000 || stack->size() != 1000) return false; 

    // pop out 750 elements : 
    int popped; 
    for (int i = 0; i < 750; i++) {
        popped = stack->pop(); 
        if(stack->empty()) return false;
    }
    if (stack->size() != 250 || stack->top() != 250 || popped != 251) return false; 

    // again push 1750 elements : 
    for (int i = 250; i < 2500; i++) stack->push(i+1); 
    if (stack->size() != 2500 || stack->top() != 2500) return false; 


    // again pop out 2480 elements : 
    for (int i = 0; i < 2480; i++) {
        popped = stack->pop(); 
        if (stack->empty()) return false; 
    }
    if (stack->size() != 20 || stack->top() != 20 || popped != 21) return false; 

    stack->clear(); 
    if (stack->size() != 0) return false; 

    return true;    // Placeholder
}

/**
 * Main function
 */
int main() {
    // Create tester instance
    StackTester tester;
    
    // Register stack implementations
    tester.add_stack(new ArrayStack());
    tester.add_stack(new ListStack());
    
    // Register test cases with implemented tests
    tester.register_test("Push Operation", test_push);
    tester.register_test("Pop Operation", test_pop);
    tester.register_test("Top Operation", test_top);
    
    // Register test cases with TODO tests
    tester.register_test("Size Operation", test_size);
    tester.register_test("Empty Operation", test_empty);
    tester.register_test("Clear Operation", test_clear);
    tester.register_test("Multiple Push/Pop", test_multiple_push_pop);
    tester.register_test("Empty Stack Operations", test_empty_stack_operations);
    tester.register_test("Array Resizing", test_array_resizing);
    tester.register_test("Stress Test", test_stress);
    
    // Run all tests
    bool all_passed = tester.run_all_tests();
    
    // Clean up
    tester.cleanup();
    
    return all_passed ? 0 : 1;
}