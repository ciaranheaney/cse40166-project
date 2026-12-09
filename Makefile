CXX      := clang++
CXXFLAGS := -std=c++17 -F/Library/Frameworks -DGL_SILENCE_DEPRECATION
LDFLAGS  := -Wl,-rpath,"/Library/Frameworks" -F/Library/Frameworks -framework SDL3 -framework OpenGL

TARGET   := exe
SRCS     := $(wildcard *.cpp)
OBJS     := $(SRCS:.cpp=.o)

all: $(TARGET)

# $(TARGET): $(OBJS)
# 	$(CXX) $(OBJS) $(LDFLAGS) -o $@

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $@

# %.o: %.cpp
# 	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
