idf_component_register(
    SRCS "main.c" "gatt_svr.c"
    INCLUDE_DIRS "."
    REQUIRES bt nvs_flash freertos
)
