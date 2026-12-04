include ../config.mk

SRCS = $(wildcard *.cpp)
OBJS := $(addprefix $(OBJ_DIR)/,$(SRCS:.cpp=.o))
DEPS := $(addprefix $(OBJ_DIR)/,$(SRCS:.cpp=.d))
TARGETS := $(addprefix $(BIN_DIR)/,$(SRCS:.cpp=.exe))

.PHONY: all clean app_text2shell app_image2shell

all: app_text2shell app_image2shell

#各appについて

#app_text2shell
app_text2shell: $(BIN_DIR)/app_text2shell.exe
app_text2shell: CPPFLAGS += -I$(TOP_DIR)/lib/output/shell -I$(TOP_DIR)/lib/core -I$(TOP_DIR)/lib/input/text
app_text2shell: LDFLAGS = $(LIB_DIR)/libdotboard_output_shell.a $(LIB_DIR)/libdotboard_input_text.a $(LIB_DIR)/libdotboard_core.a

$(BIN_DIR)/app_text2shell.exe: $(OBJ_DIR)/app_text2shell.o $(LDFLAGS)
	@mkdir -p $(BIN_DIR) $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) -o $@ $< $(LDFLAGS)

$(OBJ_DIR)/app_text2shell.o: app_text2shell.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) -c $< -o $@ 

#app_image2shell
ifeq ($(WITH_OPENCV), 1)
app_image2shell: $(BIN_DIR)/app_image2shell.exe
app_image2shell: CPPFLAGS +=-I$(TOP_DIR)/lib/output/shell -I$(TOP_DIR)/lib/core -I$(TOP_DIR)/lib/input/image $(OPENCV_CFLAGS)
app_image2shell: LDFLAGS = $(LIB_DIR)/libdotboard_output_shell.a $(LIB_DIR)/libdotboard_input_image.a $(LIB_DIR)/libdotboard_core.a $(OPENCV_LIBS)

$(BIN_DIR)/app_image2shell.exe: $(OBJ_DIR)/app_image2shell.o $(LDFLAGS)
	@mkdir -p $(BIN_DIR) $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) -o $@ $< $(LDFLAGS)

$(OBJ_DIR)/app_image2shell.o: app_image2shell.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) -c $< -o $@ 
endif

-include $(DEPS)

clean:
	rm -f $(TARGETS) $(OBJS) $(DEPS)
