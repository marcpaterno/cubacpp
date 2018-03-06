CUBA_DIR=${HOME}
CXX=g++-7
#CXX=clang++
CPPFLAGS=-I ${CUBA_DIR}/include -I ..
CXXFLAGS=-O3 -ffast-math -march=native -std=c++17 -Wall
LDFLAGS=-L ${CUBA_DIR}/lib
HEADERS=$(wildcard ../cubacpp/*.hh)
all: test_integration test_integrand

test_integration: test_integration.cc $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< ${LDFLAGS} -lcuba

test_integrand: test_integrand.cc ../cubacpp/integrand.hh ../cubacpp/integrand_traits.hh
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< $(LDFLAGA)

test: test_integration test_integrand
	./test_integration
	./test_integrand

clean:
	rm -f test_integration
