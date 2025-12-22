CXX      := g++-15
CXXFLAGS := -std=c++20 -fmodules-ts -Wall -g
LDLIBS   := -lncurses

SRC = \
	core/mode.cc \
	core/observer.cc \
	core/subject.cc \
	core/position.cc \
	lib/ncurses_context.cc \
	models/document_buffer.cc \
	models/document_history.cc \
	models/file_io.cc \
	models/bottom_bar.cc \
	models/document_layout.cc \
	models/model.cc \
	views/view.cc \
	views/syntax_highlighter.cc \
	views/document_view.cc \
	views/status_view.cc \
	commands/command.cc \
	commands/command_factory.cc \
	commands/motion/simple_motion_command.cc \
	commands/motion/go_to_line_command.cc \
	commands/motion/search_command.cc \
	commands/motion/find_char_command.cc \
	commands/motion/repeat_find_char_command.cc \
	commands/motion/scroll_command.cc \
	commands/mode/mode_change_command.cc \
	commands/editing/backspace_command.cc \
	commands/editing/join_lines_command.cc \
	commands/editing/operator_command.cc \
	commands/editing/open_line_command.cc \
	commands/editing/substitute_command.cc \
	commands/editing/paste_command.cc \
	commands/editing/erase_char_command.cc \
	commands/misc/undo_command.cc \
	commands/misc/file_info_command.cc \
	commands/misc/write_command.cc \
	commands/misc/quit_command.cc \
	commands/misc/write_quit_command.cc \
	commands/factories/operator_command_factory.cc \
	commands/factories/find_char_command_factory.cc \
	commands/factories/command_mode_factory.cc \
	commands/factories/search_mode_factory.cc \
	commands/editing/insert_text_command.cc \
	commands/editing/insert_session_end_command.cc \
	commands/factories/insert_mode_factory.cc \
	commands/bindings.cc \
	controllers/command_invoker.cc \
	commands/misc/repeat_command.cc \
	controllers/command_parser.cc \
	controllers/controller.cc \
	core/subject-impl.cc \
	lib/ncurses_context-impl.cc \
	models/document_buffer-impl.cc \
	models/document_history-impl.cc \
	models/file_io-impl.cc \
	models/bottom_bar-impl.cc \
	models/document_layout-impl.cc \
	models/model-impl.cc \
	views/view-impl.cc \
	views/syntax_highlighter-impl.cc \
	views/document_view-impl.cc \
	views/status_view-impl.cc \
	commands/motion/simple_motion_command-impl.cc \
	commands/motion/go_to_line_command-impl.cc \
	commands/motion/search_command-impl.cc \
	commands/motion/find_char_command-impl.cc \
	commands/motion/repeat_find_char_command-impl.cc \
	commands/motion/scroll_command-impl.cc \
	commands/mode/mode_change_command-impl.cc \
	commands/editing/backspace_command-impl.cc \
	commands/editing/join_lines_command-impl.cc \
	commands/editing/operator_command-impl.cc \
	commands/editing/open_line_command-impl.cc \
	commands/editing/substitute_command-impl.cc \
	commands/editing/paste_command-impl.cc \
	commands/editing/erase_char_command-impl.cc \
	commands/misc/undo_command-impl.cc \
	commands/misc/file_info_command-impl.cc \
	commands/misc/write_command-impl.cc \
	commands/misc/quit_command-impl.cc \
	commands/misc/write_quit_command-impl.cc \
	commands/factories/operator_command_factory-impl.cc \
	commands/factories/find_char_command_factory-impl.cc \
	commands/factories/command_mode_factory-impl.cc \
	commands/factories/search_mode_factory-impl.cc \
	commands/editing/insert_text_command-impl.cc \
	commands/editing/insert_session_end_command-impl.cc \
	commands/factories/insert_mode_factory-impl.cc \
	controllers/command_invoker-impl.cc \
	commands/misc/repeat_command-impl.cc \
	controllers/command_parser-impl.cc \
	controllers/controller-impl.cc \
	vm.cc \
	vm-impl.cc \
	main.cc

OBJECTS = ${SRC:.cc=.o}
DEPENDS = ${OBJECTS:.o=.d}

EXEC    = vm

HEADERS = sstream iostream fstream memory string algorithm cctype initializer_list stdexcept utility vector cstddef optional variant unordered_set

${EXEC}: gcm.cache ${OBJECTS}
	${CXX} ${OBJECTS} -o ${EXEC} ${CXXFLAGS} ${LDLIBS}

gcm.cache:
	${CXX} ${CXXFLAGS} -c -x c++-system-header ${HEADERS}

%.o: %.cc gcm.cache
	${CXX} ${CXXFLAGS} -MMD -MP -c $< -o $@

-include ${DEPENDS}

.PHONY: clean prod

clean:
	rm -rf ${EXEC} ${OBJECTS} ${DEPENDS} gcm.cache

prod: ${EXEC}
	rm -rf ${OBJECTS} ${DEPENDS} gcm.cache
