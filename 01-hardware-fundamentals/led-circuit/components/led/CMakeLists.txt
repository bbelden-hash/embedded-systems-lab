idf_component_register(
    SRCS "led.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES gpio_mmio # led needs access to gpio_mmio when compiling and linking
)

# LED component will rely on the GPIO component to manipulate the hardware. 
