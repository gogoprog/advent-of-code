
OUTD = outd
OUT = out
OUTR = outr

CXX = g++
CXXFLAGS = -std=c++23
LDFLAGS =

debug: $(OUTD)

release: $(OUT)

retail: $(OUTR)

$(OUTD): main.cpp ../../common_fast.h
	$(CXX) $(CXXFLAGS) main.cpp -o $@ -g -fsanitize=address,undefined -fno-omit-frame-pointer $(LDFLAGS)

$(OUT): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $@ -O3 -g -static -static-libgcc -static-libstdc++ -fno-exceptions $(LDFLAGS)

$(OUTR): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $@ -O3 -static -static-libgcc -static-libstdc++ -fno-exceptions $(LDFLAGS)

clean:
	rm -f $(OUTD) $(OUT) $(OUTR)

run-debug:
	ASAN_OPTIONS=handle_abort=1:detect_leaks=0 ./outd

run-release:
	./out

run-retail:
	./outr

