# ejecutable de pruebas
add_executable(test_ac_power test_ac_power.c)

# enlazar con las bibliotecas necesarias
target_link_libraries(test_ac_power PRIVATE m)

# incluir directorios de cabeceras
target_include_directories(test_ac_power PRIVATE ../src)

# registrar prueba
add_test(NAME test_ac_power COMMAND test_ac_power)