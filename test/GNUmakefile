CUBA_DIR=${HOME}
CXX=g++-7
CPPFLAGS=-I ${CUBA_DIR}/include -I ..
CXXFLAGS=-O3 -ffast-math -march=native -std=c++17 -Wall
LDFLAGS=-L ${CUBA_DIR}/lib
all: test_integration test_integrand

test_integration: test_integration.cc ../cubacpp/cubacpp.hh ../cubacpp/integrand.hh
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< ${LDFLAGS} -lcuba

test_integrand: test_integrand.cc ../cubacpp/integrand.hh
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $< $(LDFLAGA)

test: test_integration test_integrand
	./test_integration
	./test_integrand

clean:
	rm -f test_integration
