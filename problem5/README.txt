UWNetID: llin6
Assignment: AMATH 483 Homework 3
Problem 5: Shared Object Library

---

To compile the shared object library:

    g++ -std=c++17 -shared -o librefBLAS.dll ref_daxpy.cpp ref_dgemv.cpp ref_dgemm.cpp

To compile and run the test program:

    g++ -std=c++17 test.cpp -I. librefBLAS.dll -o test_shared
    .\test_shared.exe

(If librefBLAS.dll is not found at runtime, use the following command before running:)
    
    $env:PATH += ";."

---

This test program verifies that the functions `daxpy` and `dgemm` work as expected.
