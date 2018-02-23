## Multidimensional Integration in C++

`cubacpp` provides a C++ binding for the excellent CUBA (http://www.feynarts.de/cuba/)
library. `cubacpp` provides no new integration facilities. It merely provides a
more convenient syntax for use of the CUBA integration routines, made possible
by the features of the C++ programming language.

## Obtaining and building the software

### Obtaining cubacpp

Please clone the repository! If you wish to contribute, fork the repository, and
send me pull requests.

### Obtaining  and building CUBA

To use `cubacpp`, you must have a copy of the CUBA software, available from
http://www.feynarts.de/cuba. The directory `scripts` contains a script for
downloading and building CUBA into a dynamic library on a Linux system. This is
the way CUBA is used in the projects in which I participate. You may need to
adjust the variable settings in the script. Building CUBA requires only a
C compiler, compliant with the C89 standard.

### Building cubacpp

There is nothing to build for `cubacpp` itself; the library is header-only. To
use `cubacpp`, you will need a compiler that support C++17. GCC v7 meets the
need, when run with the flag `-std=c++17`. Clang v5 meets the need, also when
run with flag `-std=c++17`. I would be happy to receive reports of other 
compilers that also suffice.

The `test` directory contains an example showing how to use the integration
functions provided by `cubacpp`. It also contains a GNUmakefile that can be
used to build the example. You may need to modify the variable definitions
at the top of the file to reflect the compiler you have installed, and the
location in which you have installed CUBA.

## Using cubacpp

The user interface of `cubacpp` consists of a few function templates, one for
each of the integration routines supplied by CUBA. Each of these function
templates takes, as its first argument, the function to be integrated. This
integrand can be supplied as any C++ callable object:

1. A free function (e.g., a C-style function).
2. An object of a class that supplies a function call operator (`operator()`),
   including an instance of `std::function`.
3. A lambda expression.

In each case, the supplied callable object must be callable with zero or more
arguments of type `double`; thus the function arguments must either be `double`,
or some other numeric type.

## Special notes for users of CosmoSIS

The `scripts` directory contains a `Dockerfile` suitable for use with the
_comsosis-docker_ delivery of CosmoSIS. Please make sure your version of
_cosmosis-docker_ is sufficiently recent; this means the version of the
GCC compiler is v7 or newer.
