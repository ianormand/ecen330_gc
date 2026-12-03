idf_component_register(SRCS main.c game.c ball.c paddle.c
                       INCLUDE_DIRS .
                       PRIV_REQUIRES esp_timer config lcd joy pin)
