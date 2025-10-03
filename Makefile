CC = g++
DEL = rm -f

SYS = $(shell uname)

DBG_FLAGS = -g

ifeq ($(SYS), Linux)
	CMP_FLAGS = -I"/usr/include/SDL2" -std=c++17 $(DBG_FLAGS)
	LNK_FLAGS = -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lenet
	EXEC_EXT =
else
ifeq ($(findstring MINGW32, $(SYS)), MINGW32)
	CMP_FLAGS = -I"C:\MinGW\include\SDL2" -I"C:\MinGW\include\enet" -std=c++17 $(DBG_FLAGS)
	LNK_FLAGS = -L"C:\MinGW\lib" -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lenet64 -lws2_32 -lwinmm
	EXEC_EXT = .exe
else
	$(info Unsupported system $(SYS))
endif
endif

## Utils

DEPS_utils/utils = utils/utils
DEPS_utils/numbers = utils/numbers
DEPS_utils/serializer = utils/serializer
DEPS_utils/serialization = utils/serialization $(DEPS_utils/serializer)
DEPS_utils/utf8 = utils/utf8
DEPS_utils/text_completer = utils/text_completer

HEADS_utils/utils = $(DEPS_utils/utils)
HEADS_utils/numbers = $(DEPS_utils/numbers) $(DEPS_utils/utils) $(DEPS_utils/serialization)
HEADS_utils/serialization = $(DEPS_utils/serialization)
HEADS_utils/utf8 = $(DEPS_utils/utf8)
HEADS_utils/text_completer = $(DEPS_utils/text_completer) $(DEPS_utils/serialization) $(DEPS_utils/utils)

## Game objects

# Data

DEPS_game/data/game_objects = game/data/game_objects $(DEPS_utils/numbers) $(DEPS_utils/serializer)
DEPS_game/data/game_settings = game/data/game_settings $(DEPS_game/data/game_objects)
DEPS_game/data/default_settings = game/data/default_settings $(DEPS_game/data/game_settings)

HEADS_game/data/game_objects = $(DEPS_game/data/game_objects) $(DEPS_utils/serialization)
HEADS_game/data/game_settings = $(DEPS_game/data/game_settings) $(DEPS_utils/serialization)
HEADS_game/data/default_settings = $(DEPS_game/data/default_settings)

# Interface

DEPS_game/interface/game_view = game/interface/game_view $(DEPS_game/data/game_objects)
DEPS_game/interface/game_observer = game/interface/game_observer $(DEPS_game/data/game_objects)
DEPS_game/interface/game_observer_hub = game/interface/game_observer_hub $(DEPS_game/interface/game_observer)
DEPS_game/inrerface/game_event_listener = game/inrerface/game_event_listener $(DEPS_game/data/game_objects)
DEPS_game/interface/game_event_listener_hub = game/interface/game_event_listener_hub $(DEPS_game/interface/game_event_listener)
DEPS_game/interface/game_advancer = game/interface/game_advancer
DEPS_game/interface/player_interface = game/interface/player_interface $(DEPS_game/data/game_objects)
DEPS_game/interface/game_settings_view = game/interface/game_settings_view $(DEPS_game/data/game_settings)
DEPS_game/interface/game_settings_observer = game/interface/game_settings_observer $(DEPS_game/data/game_settings)
DEPS_game/interface/game_settings_observer_hub = game/interface/game_settings_observer_hub $(DEPS_game/interface/game_settings_observer) $(DEPS_game/interface/game_settings_view)
DEPS_game/interface/game_settings_manipulator = game/interface/game_settings_manipulator $(DEPS_game/data/game_objects)
DEPS_game/interface/game_creator = game/interface/game_creator $(DEPS_game/interface/game_settings_view) $(DEPS_game/interface/game_settings_manipulator) $(DEPS_game/interface/game_settings_observer_hub) $(DEPS_game/interface/game_view) $(DEPS_game/interface/player_interface) $(DEPS_game/interface/game_advancer) $(DEPS_game/interface/game_event_listener_hub)
DEPS_game/interface/observed_game_settings = game/interface/observed_game_settings $(DEPS_game/interface/game_settings_view) $(DEPS_game/interface/game/interface/game_settings_observer)

HEADS_game/interface/game_observer_hub = $(DEPS_game/interface/game_observer_hub)
HEADS_game/interface/game_event_listener_hub = $(DEPS_game/interface/game_event_listener_hub)
HEADS_game/interface/game_settings_observer_hub = $(DEPS_game/interface/game_settings_observer_hub)
HEADS_game/interface/observed_game_settings = $(DEPS_game/interface/observed_game_settings) $(DEPS_game/data/default_settings) $(DEPS_utils/utils)

# Logic

DEPS_game/logic/geometry = game/logic/geometry $(DEPS_utils/numbers)
DEPS_game/logic/maze = game/logic/maze $(DEPS_game/data/game_objects)
DEPS_game/logic/logic = game/logic/logic $(DEPS_game/logic/maze) $(DEPS_game/data/game_objects)
DEPS_game/logic/game = game/logic/game $(DEPS_game/logic/maze) $(DEPS_utils/numbers) $(DEPS_game/data/game_objects) $(DEPS_game/interface/game_view) $(DEPS_game/interface/game_advancer) $(DEPS_game/interface/player_interface) $(DEPS_game/interface/game_observer_hub) $(DEPS_game/interface/game_event_listener_hub)
DEPS_game/logic/game_extrapolator = game/logic/game_extrapolator $(DEPS_game/interface/game_observer) $(DEPS_game/interface/game_view) $(DEPS_game/interface/game_advancer) $(DEPS_game/interface/game_event_listener_hub) $(DEPS_game/interface/player_interface) $(DEPS_game/logic/maze)

HEADS_game/logic/geometry = $(DEPS_game/logic/geometry) $(DEPS_utils/utils) $(DEPS_utils/serialization)
HEADS_game/logic/maze = $(DEPS_game/logic/maze) $(DEPS_utils/utils)
HEADS_game/logic/logic = $(DEPS_game/logic/logic) $(DEPS_game/logic/geometry)
HEADS_game/logic/game = $(DEPS_game/logic/game) $(DEPS_utils/utils) $(DEPS_game/logic/geometry) $(DEPS_game/logic/logic)
HEADS_game/logic/game_extrapolator = $(DEPS_game/logic/game_extrapolator) $(DEPS_game/logic/geometry) $(DEPS_game/logic/logic)

# Setup

DEPS_game/setup/game_settings_manager = game/setup/game_settings_manager $(DEPS_game/interface/game_settings_view) $(DEPS_game/interface/game_settings_manipulator) $(DEPS_game/interface/game_settings_observer) $(DEPS_game/interface/game_settings_observer_hub)
DEPS_game/setup/local_game_creator = game/setup/local_game_creator $(DEPS_game/setup/game_settings_manager) $(DEPS_game/interface/game_creator) $(DEPS_game/logic/game)
DEPS_game/setup/remote_game_creator = game/setup/remote_game_creator $(DEPS_game/interface/game_creator) $(DEPS_game/interface/observed_game_settings) $(DEPS_game/interface/game_settings_observer_hub) $(DEPS_game/logic/game_extrapolator) $(DEPS_network/client/game_client)

HEADS_game/setup/game_settings_manager = $(DEPS_game/setup/game_settings_manager) $(DEPS_utils/utils)
HEADS_game/setup/local_game_creator = $(DEPS_game/setup/local_game_creator) $(DEPS_game/data/default_settings)
HEADS_game/setup/remote_game_creator = $(DEPS_game/setup/remote_game_creator)

## Network

DEPS_network/protocol = network/protocol

# Utils

DEPS_network/utils/network = network/utils/network
DEPS_network/utils/client = network/utils/client network/utils/network
DEPS_network/utils/server = network/utils/server network/utils/network
DEPS_network/utils/packet_router = network/utils/packet_router

HEADS_network/utils/network = $(DEPS_network/utils/network)
HEADS_network/utils/client = $(DEPS_network/utils/client)
HEADS_network/utils/server = $(DEPS_network/utils/server)
HEADS_network/utils/packet_router = $(DEPS_network/utils/packet_router) $(DEPS_utils/serialization)

# Server

DEPS_network/server/settings_server = network/server/settings_server $(DEPS_network/utils/network) $(DEPS_network/utils/packet_router) $(DEPS_game/setup/setup/game_settings_manager)
DEPS_network/server/game_logic_server = network/server/game_logic_server $(DEPS_network/utils/network) $(DEPS_network/utils/packet_router) $(DEPS_game/interface/game_settings_observer_hub) $(DEPS_game/interface/player_interface)
DEPS_network/server/game_server = network/server/game_server $(DEPS_network/server/settings_server) $(DEPS_network/server/game_logic_server) $(DEPS_network/utils/server) $(DEPS_network/utils/packet_router) $(DEPS_game/setup/game_settings_manager) $(DEPS_game/logic/game)

HEADS_network/server/settings_server = $(DEPS_network/server/settings_server) $(DEPS_network/protocol) $(DEPS_utils/serialization)
HEADS_network/server/game_logic_server = $(DEPS_network/server/game_logic_server) $(DEPS_network/protocol) $(DEPS_utils/serialization)
HEADS_network/server/game_server = $(DEPS_network/server/game_server) $(DEPS_network/protocol) $(DEPS_game/data/default_settings)

# Clinet

DEPS_network/client/settings_client = network/client/settings_client $(DEPS_network/utils/packet_router) $(DEPS_network/utils/client) $(DEPS_game/interface/game_settings_observer) $(DEPS_game/interface/game_settings_manipulator)
DEPS_network/client/game_logic_client = network/client/game_logic_client $(DEPS_network/utils/packet_router) $(DEPS_network/utils/client) $(DEPS_game/interface/game_observer_hub) $(DEPS_game/interface/player_interface)
DEPS_network/client/game_client = network/client/game_client $(DEPS_network/client/settings_client) $(DEPS_network/client/game_logic_client) $(DEPS_network/utils/client) $(DEPS_network/utils/packet_router)

HEADS_network/client/settings_client = $(DEPS_network/client/settings_client) $(DEPS_network/protocol) $(DEPS_utils/serialization)
HEADS_network/client/game_logic_client = $(DEPS_network/client/game_logic_client) $(DEPS_network/protocol) $(DEPS_utils/serialization)
HEADS_network/client/game_client = $(DEPS_network/client/game_client) $(DEPS_network/protocol)

## GUI

DEPS_gui/gui = gui/gui

HEADS_gui/gui = $(DEPS_gui/gui) $(DEPS_gui/utils/clock)

# Utils

DEPS_gui/utils/utils = gui/utils/utils
DEPS_gui/utils/colors = gui/utils/colors
DEPS_gui/utils/clock = gui/utils/clock
DEPS_gui/utils/sounds = gui/utils/sounds
DEPS_gui/utils/texts = gui/utils/texts $(DEPS_gui/utils/utils)
DEPS_gui/utils/images = gui/utils/images $(DEPS_gui/utils/utils)
DEPS_gui/utils/subview = gui/utils/subview $(DEPS_gui/utils/utils)
DEPS_gui/utils/subview_manager = gui/utils/subview_manager $(DEPS_gui/utils/subview)
DEPS_gui/utils/button = gui/utils/button $(DEPS_gui/utils/subview)
DEPS_gui/utils/textbox = gui/utils/textbox $(DEPS_gui/utils/texts) $(DEPS_gui/utils/subview) $(DEPS_utils/text_completer)
DEPS_gui/utils/number_button = gui/utils/number_button $(DEPS_gui/utils/subview) $(DEPS_gui/utils/subview_manager) $(DEPS_gui/utils/button) $(DEPS_gui/utils/texts)
DEPS_gui/utils/options_menu = gui/utils/options_menu $(DEPS_gui/utils/subview) $(DEPS_gui/utils/subview_manager) $(DEPS_gui/utils/button) $(DEPS_gui/utils/texts) $(DEPS_gui/utils/utils)
DEPS_gui/utils/tab_view = gui/utils/tab_view $(DEPS_gui/utils/subview) $(DEPS_gui/utils/subview_manager) $(DEPS_gui/utils/button) $(DEPS_gui/utils/texts)
DEPS_gui/utils/effects_manager = gui/utils/effects_manager
DEPS_gui/utils/fadeout = gui/utils/fadeout $(DEPS_gui/utils/utils) $(DEPS_gui/utils/effects_manager)

HEADS_gui/utils/utils = $(DEPS_gui/utils/utils)
HEADS_gui/utils/colors = $(DEPS_gui/utils/colors)
HEADS_gui/utils/clock = $(DEPS_gui/utils/clock)
HEADS_gui/utils/sounds = $(DEPS_gui/utils/sounds)
HEADS_gui/utils/texts = $(DEPS_gui/utils/texts)
HEADS_gui/utils/images = $(DEPS_gui/utils/images)
HEADS_gui/utils/subview = $(DEPS_gui/utils/subview)
HEADS_gui/utils/subview_manager = $(DEPS_gui/utils/subview_manager)
HEADS_gui/utils/button = $(DEPS_gui/utils/button)
HEADS_gui/utils/textbox = $(DEPS_gui/utils/textbox) $(DEPS_utils/utf8)
HEADS_gui/utils/number_button = $(DEPS_gui/utils/number_button) $(DEPS_gui/utils/colors)
HEADS_gui/utils/options_menu = $(DEPS_gui/utils/options_menu) $(DEPS_gui/utils/colors)
HEADS_gui/utils/tab_view = $(DEPS_gui/utils/tab_view)
HEADS_gui/utils/effects_manager = $(DEPS_gui/utils/effects_manager)
HEADS_gui/utils/fadeout = $(DEPS_gui/utils/fadeout)

# Controls

DEPS_gui/controls/controller = gui/controls/controller $(DEPS_game/data/game_objects)
DEPS_gui/controls/keyset = gui/controls/keyset $(DEPS_gui/controls/controller)

HEADS_gui/controls/keyset = $(DEPS_gui/controls/keyset) $(DEPS_utils/serialization) $(DEPS_utils/utils)

# Game

DEPS_gui/game/tank_images = gui/game/tank_images $(DEPS_gui/utils/utils)
DEPS_gui/game/upgrade_images = gui/game/upgrade_images $(DEPS_gui/utils/utils) $(DEPS_game/data/game_objects)
DEPS_gui/game/shard_effect = gui/game/shard_effect $(DEPS_utils/numbers) $(DEPS_gui/utils/effects_manager) $(DEPS_gui/game/tank_images)
DEPS_gui/game/game_drawer = gui/game/game_drawer $(DEPS_game/data/game_settings) $(DEPS_game/interface/game_view) $(DEPS_gui/utils/utils) $(DEPS_gui/utils/texts) $(DEPS_gui/game/tank_images)
DEPS_gui/game/game_gui = gui/game/game_gui $(DEPS_gui/gui) $(DEPS_game/data/game_settings) $(DEPS_game/interface/game_view) $(DEPS_game/interface/game_advancer) $(DEPS_game/interface/player_interface) $(DEPS_game/interface/game_event_listener_hub) $(DEPS_gui/controls/controller) $(DEPS_gui/game/game_drawer) $(DEPS_gui/game/score_board)
DEPS_gui/game/score_board = gui/game/score_board $(DEPS_gui/gui) $(DEPS_gui/utils/texts) $(DEPS_game/interface/game_view) $(DEPS_game/data/game_settings)

HEADS_gui/game/tank_images = $(DEPS_gui/game/tank_images) $(DEPS_gui/utils/images) $(DEPS_utils/utils)
HEADS_gui/game/upgrade_images = $(DEPS_gui/game/upgrade_images) $(DEPS_gui/utils/images)
HEADS_gui/game/shard_effect = $(DEPS_gui/game/shard_effect)  $(DEPS_gui/utils/fadeout) $(DEPS_utils/utils) $(DEPS_game/logic/geometry)
HEADS_gui/game/game_drawer = $(DEPS_utils/utils) $(DEPS_gui/game/game_drawer) $(DEPS_gui/game/upgrade_images) $(DEPS_gui/game/shard_effect) $(DEPS_gui/utils/utils) $(DEPS_gui/utils/images) $(DEPS_gui/utils/colors) $(DEPS_gui/utils/fadeout) $(DEPS_game/logic/geometry) $(DEPS_game/logic/logic)
HEADS_gui/game/game_gui = $(DEPS_gui/game/game_gui) $(DEPS_gui/utils/sounds)
HEADS_gui/game/score_board = $(DEPS_gui/game/score_board) $(DEPS_gui/utils/colors) $(DEPS_gui/utils/sounds) $(DEPS_gui/game/tank_images)

# Menu

DEPS_gui/menu/menu_common = gui/menu/menu_common $(DEPS_gui/utils/texts)
DEPS_gui/menu/game_startup_menu = gui/menu/game_startup_menu $(DEPS_gui/utils/subview) $(DEPS_gui/utils/button) $(DEPS_gui/utils/textbox) $(DEPS_gui/utils/subview_manager) $(DEPS_gui/utils/texts) $(DEPS_game/interface/game_creator) $(DEPS_network/utils/client)
DEPS_gui/menu/game_settings_menu = gui/menu/game_settings_menu $(DEPS_gui/utils/subview) $(DEPS_gui/utils/tab_view) $(DEPS_gui/utils/button) $(DEPS_gui/utils/textbox) $(DEPS_gui/utils/options_menu) $(DEPS_gui/utils/number_button) $(DEPS_gui/utils/texts) $(DEPS_game/interface/game_creator)
DEPS_gui/menu/key_choice_button = gui/menu/key_choice_button $(DEPS_gui/utils/subview) $(DEPS_gui/utils/texts)
DEPS_gui/menu/player_settings = gui/menu/player_settings $(DEPS_game/interface/game_settings_view) $(DEPS_game/interface/game_settings_manipulator)
DEPS_gui/menu/players_menu = gui/menu/players_menu $(DEPS_game/interface/game_settings_view) $(DEPS_game/interface/game_settings_manipulator) $(DEPS_gui/utils/subview_manager) $(DEPS_gui/utils/subview) $(DEPS_gui/utils/button) $(DEPS_gui/utils/textbox) $(DEPS_gui/menu/key_choice_button) $(DEPS_gui/menu/player_settings) $(DEPS_gui/controls/keyset)
DEPS_gui/menu/main_menu = gui/menu/main_menu $(DEPS_gui/gui) $(DEPS_gui/utils/subview_manager) $(DEPS_gui/menu/players_menu) $(DEPS_gui/menu/game_startup_menu) $(DEPS_gui/menu/game_settings_menu) $(DEPS_gui/game/game_gui)

HEADS_gui/menu/menu_common = $(DEPS_gui/menu/menu_common)
HEADS_gui/menu/game_startup_menu = $(DEPS_gui/menu/game_startup_menu) $(DEPS_gui/game/local_game_creator) $(DEPS_gui/game/remote_game_creator) $(DEPS_gui/game_network/protocol) $(DEPS_gui/game_network/remote_game_creator) $(DEPS_gui/menu/colors) $(DEPS_gui/menu/sounds)
HEADS_gui/menu/game_settings_menu = $(DEPS_gui/menu/game_settings_menu) $(DEPS_gui/menu/menu_common) $(DEPS_gui/utils/colors) $(DEPS_gui/utils/images) $(DEPS_gui/utils/utils) $(DEPS_gui/game/tank_images) $(DEPS_gui/game/upgrade_images) $(DEPS_utils/utils)
HEADS_gui/menu/key_choice_button = $(DEPS_gui/menu/key_choice_button)
HEADS_gui/menu/player_settings = $(DEPS_gui/menu/player_settings) $(DEPS_utils/utils)
HEADS_gui/menu/players_menu = $(DEPS_gui/menu/players_menu) $(DEPS_gui/menu/menu_common) $(DEPS_gui/utils/colors) $(DEPS_gui/utils/utils) $(DEPS_gui/game/tank_images)
HEADS_gui/menu/main_menu = $(DEPS_gui/menu/main_menu) $(DEPS_gui/utils/colors)

## Executables

HEADS_client_main = $(DEPS_gui/gui) $(DEPS_gui/utils/sounds) $(DEPS_gui/utils/images) $(DEPS_gui/utils/texts) $(DEPS_gui/menu/main_menu) $(DEPS_gui/controls/keyset) $(DEPS_utils/text_completer)
HEADS_server_main = $(DEPS_network/network) $(DEPS_network/server/game_server)

CLIENT_OBJECTS := client_main game/logic/game_extrapolator gui/gui gui/menu/main_menu gui/menu/players_menu gui/menu/player_settings gui/menu/game_settings_menu gui/menu/game_startup_menu gui/menu/menu_common gui/menu/key_choice_button gui/game/game_gui gui/game/game_drawer gui/game/score_board gui/utils/utils gui/utils/clock gui/utils/colors gui/utils/texts gui/controls/keyset game/setup/local_game_creator game/setup/remote_game_creator gui/utils/sounds gui/utils/images gui/game/tank_images gui/game/upgrade_images gui/game/shard_effect gui/utils/subview gui/utils/subview_manager gui/utils/button gui/utils/textbox gui/utils/number_button gui/utils/options_menu gui/utils/tab_view utils/utf8 utils/text_completer gui/utils/effects_manager gui/utils/fadeout network/utils/client network/client/game_client network/client/settings_client network/client/game_logic_client game/interface/observed_game_settings
SERVER_OBJECTS := server_main network/server/game_server network/server/settings_server network/server/game_logic_server network/utils/server
COMMON_OBJECTS := game/data/game_objects utils/utils game/logic/game game/logic/geometry game/logic/maze game/setup/game_settings_manager utils/numbers game/data/default_settings game/data/game_settings game/logic/logic utils/serialization game/interface/game_settings_observer_hub game/interface/game_observer_hub game/interface/game_event_listener_hub network/utils/network network/utils/packet_router

CLIENT_EXEC := tank_trouble
SERVER_EXEC := server

OBJECTS_$(CLIENT_EXEC) := $(COMMON_OBJECTS) $(CLIENT_OBJECTS)

OBJECTS_$(SERVER_EXEC) := $(COMMON_OBJECTS) $(SERVER_OBJECTS)

# Rules
OBJECTS = $(COMMON_OBJECTS) $(SERVER_OBJECTS) $(CLIENT_OBJECTS)

OBJECTS := $(addprefix build/,$(addsuffix .o,$(OBJECTS)))
SERVER_EXEC := $(addprefix build/,$(addsuffix $(EXEC_EXT),$(SERVER_EXEC)))
CLIENT_EXEC := $(addprefix build/,$(addsuffix $(EXEC_EXT),$(CLIENT_EXEC)))
EXECUTABLES := $(CLIENT_EXEC) $(SERVER_EXEC)

all: client server

.PHONY: client server

client: $(CLIENT_EXEC)

server: $(SERVER_EXEC)

clear:
	$(DEL) $(OBJECTS)

clear_all: clear
	$(DEL) $(EXECUTABLES)

.SECONDEXPANSION:
$(EXECUTABLES): build/%$(EXEC_EXT): $$(addprefix build/,$$(addsuffix .o,$$(OBJECTS_$$*)))
	mkdir -p $(dir $@)
	$(CC) $(CMP_FLAGS) $^ -o $@ $(LNK_FLAGS)
	
$(OBJECTS): build/%.o: src/%.cpp $$(addprefix src/,$$(addsuffix .h,$$(HEADS_$$*)))
	mkdir -p $(dir $@)
	$(CC) $(CMP_FLAGS) -c $< -o $@
