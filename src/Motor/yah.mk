# el motor se conserva como repositorio separado al lado del juego
YAH_DIR ?= ../../../YAH-MVP-TEMP
YAH_SRC = $(YAH_DIR)/src
YAH_CORE = $(addprefix $(YAH_SRC)/,api/core/yah_hash.c api/core/yah_types.c api/io/yah_json.c api/ecs/yah_vtable.c api/gameloop/gameloop.c api/actions/yah_actions.c api/physics/yah_physics.c api/game/yah_game.c)
YAH_HEADERS = $(wildcard $(YAH_SRC)/*.h $(YAH_SRC)/api/*/*.h $(YAH_SRC)/graphics/*/*.h)
YAH_CPPFLAGS = -I"$(YAH_SRC)"
