# My Personal C Library

This repository is a personal library for common usefull funcitonality ranging from collections, allocators, sorters, etc. built by me. 

## What's built

### Allocator

-> A standard exposed arena allocator api for data creation and allocation intensive applications.
   Distributes the costs of allocating multiple data at different times by allocating a bigger chunk once and landing pointers to it's storaging at each call.

   Use with:
   ```c
   #include "<path_to_this_root>/include/jcl_lib/arena.h"
   ```

### Collections

-> A deque list implementation that could be used both as a stack or as a queue for maximum functionality and versatility possible.
   Implements common functions and methods as well as an interator api for the structure itself. 
   
   Use with:
   ```c
   #include "<path_to_this_root>/include/jcl_lib/deque.h"
   ```


### Testing

Standard unit-testing is also being provided for each module.
You can run the tests with:

```bash
make test
```

### Building with other projects

To build and link this project with other projects make sure you have the libs built. You can inspect the `Makefile` present in this root or just run `make clean && make` for a standard build.
Afterwards you just have to link your project against the desired lib file present in the (potentially) new directory `lib` also in this root (read the Makefile to determine the correct lib name to link against). 


