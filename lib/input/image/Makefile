include ../../../config.mk

ifeq ($(WITH_OPENCV),1)

SRCS   := image2board_converter.cpp
OBJS   := $(addprefix $(OBJ_DIR)/,$(SRCS:.cpp=.o))
DEPS   := $(OBJS:.o=.d)
TARGET := $(LIB_DIR)/libdotboard_input_image.a

CPPFLAGS += -I$(TOP_DIR)/lib/core
CPPFLAGS += $(OPENCV_CFLAGS)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(LIB_DIR)
	ar rcs $@ $^

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

else

.PHONY: all clean
all clean:
	@:

endif