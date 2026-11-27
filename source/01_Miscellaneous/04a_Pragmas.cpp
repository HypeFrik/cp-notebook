#pragma GCC optimize(”O3,no-stack-protector,unroll-loops”)
#pragma GCC target(”avx2,fma,bmi,bmi2,lzcnt,popcnt”) // no avx2 for recursion heavy
#pragma GCC target(”sse4.2,bmi,bmi2,lzcnt,popcnt”) // if avx2 gives CE