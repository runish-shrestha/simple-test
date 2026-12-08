# Architecture Design Document: Simple-Test Framework

## 1. Overview
The goal is to build a high-performance, simple-to-use unit testing framework for C. This is a "modern" C testing framework---doesn't work on anything that doesn't use C23 or higher. The primary focus is on testing **pure functions** with a heavy emphasis on **speed** and **scalability**, particularly for **randomized stress testing**.

## 2. Core Principles
*   **Simplicity**: Minimize the complexity of the API and the internal logic.
*   **Speed**: Ensure the "hot path" (the test execution loop) is $O(1)$ with minimal overhead.
*   **Type Erasure**: Leverage `ST_GenericArray` to handle arbitrary data types while maintaining safety.
*   **Separation of Concerns**: Distinguish clearly between Data-Driven testing and Randomized testing.

## 3. Data Model
### 3.1 The `usercase` Struct
To maintain a clean and human-friendly API, the framework assumes the user provides a custom struct representing a single test case.
```c
// Example of user-defined struct
typedef struct {
    int input_a;
    int input_b;
    int expected_result; // The "Expected" value for the pure function
} MyTest;
```

### 3.2 `ST_GenericArray` (The Backbone)
The framework uses `ST_GenericArray` as the primary storage for Data-Driven tests. It provides:
*   Contiguous memory for performance.
*   Type erasure via `item_size` and `count` metadata.
*   Automatic bounds checking to ensure memory safety.

## 4. Test Suite Architecture
The framework is split into two distinct suite types to avoid complex conditional logic and optimize for different use cases.

### 4.1 `ST_TestSuite` (Data-Driven)
Used for standard unit/integration tests where the input/output pairs are known at compile time.
*   **Data Storage**: `ST_GenericArray` containing the `usercase` structs.
*   **Total Calculation**: Dynamically derived from `array->count`.
*   **Failure Handling**: **Index Collection**.
    *   Only the index of the failed test is stored in memory.
    *   The final report looks up the data at that index to print "Expected vs. Got."
*   **Report Style**: Consolidated summary printed to the console.

### 4.2 `ST_RandomizedTestSuite` (Randomized/Stress)
Used for property-based testing and high-volume stress testing.
*   **Data Source**: A user-provided **Generator Function** and a loop iteration count.
*   **Total Calculation**: Dynamically derived from the requested iteration count.
*   **Failure Handling**: **File Streaming**.
    *   Failures are streamed directly to a text file on disk.
    *   This ensures $O(1)$ memory usage regardless of how many failures occur during a stress test.
*   **Report Style**: A persistent log file for post-mortem analysis of failures.

## 5. Execution Flow (The Runner)
The framework provides a unified execution logic that varies only in how it populates the `usercase` struct.

1.  **Initialize**: Create the suite and define the function pointer to be tested.
2.  **Loop**:
    *   **Source Selection**:
        *   *Data-Driven*: Retrieve the `usercase` from the `ST_GenericArray` at the current index.
        *   *Randomized*: Call the user's Generator Function to populate a stack-allocated `usercase` struct.
    *   **Execute**: Invoke the pure function using the inputs from the `usercase`.
    *   **Compare**: Check the result against `usercase.expected_result`.
    *   **Log**: If a mismatch occurs, record the failure (Index in memory or String to file).
3.  **Finalize**: Calculate statistics (Total, Successes, Failures) and output the summary.

## 6. Performance & Safety Considerations
*   **Memory Safety**: All array access is gated by the `ST_GenericArray` count. No raw pointer arithmetic is exposed to the runner.
*   **Hot Path Optimization**: During the test loop, no string formatting or heavy logic occurs. Only pointer comparisons and basic arithmetic are performed.
*   **Scalability**: By using a text file for randomized failures, the framework can handle millions of iterations without increasing the heap memory footprint.
