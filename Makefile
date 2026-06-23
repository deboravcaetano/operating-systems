CC = gcc

GLIB_CFLAGS := $(shell pkg-config --cflags glib-2.0)
GLIB_LIBS   := $(shell pkg-config --libs glib-2.0)

CFLAGS := -Wall -g -Iinclude $(GLIB_CFLAGS) -O2
LDFLAGS := $(GLIB_LIBS)

OBJ_CONTROLLER = obj/pipes/main_pipe.o \
                 obj/pipes/private_pipe.o \
                 obj/utils/utility.o \
                 obj/controller/main.o \
                 obj/controller/controller_info.o \
                 obj/controller/log.o \
                 obj/controller/execute_controller/execute_controller.o \
                 obj/controller/execute_controller/handle_notify_end.o \
                 obj/controller/execute_controller/handle_request.o \
                 obj/controller/execute_controller/handle_shutdown.o \
                 obj/controller/execute_controller/handle_status.o \
                 obj/controller/communication.o \
                 obj/controller/scheduler/fcfs.o \
                 obj/controller/scheduler/random.o \
                 obj/controller/scheduler/stride.o \
                 obj/controller/scheduler/round-robin.o \
                 obj/controller/try_schedule_next.o \
                 obj/controller/scheduler/mlfq.o

OBJ_RUNNER = obj/pipes/main_pipe.o \
             obj/pipes/private_pipe.o \
             obj/utils/utility.o \
             obj/runner/main.o \
             obj/runner/process_message/process_message.o \
             obj/runner/process_message/process_request.o \
             obj/runner/process_message/process_shutdown.o \
             obj/runner/process_message/process_status.o \
             obj/runner/communication.o \
             obj/runner/runner_info.o

all: folders bin/controller bin/runner

folders:
	@mkdir -p src/controller src/runner src/utils include obj/controller obj/runner obj/utils obj/pipes obj/runner/process_message obj/controller/execute_controller obj/controller/scheduler bin tmp

bin/controller: $(OBJ_CONTROLLER)
	$(CC) $^ -o $@ $(LDFLAGS)

bin/runner: $(OBJ_RUNNER)
	$(CC) $^ -o $@ $(LDFLAGS)

obj/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

obj/controller/%.o: src/controller/%.c
	$(CC) $(CFLAGS) -c $< -o $@

obj/runner/%.o: src/runner/%.c
	$(CC) $(CFLAGS) -c $< -o $@

obj/utils/%.o: src/utils/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj/* tmp/* bin/*