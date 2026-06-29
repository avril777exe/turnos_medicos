$env:PATH = "C:\w64devkit\w64devkit\bin;" + $env:PATH

& "C:\w64devkit\w64devkit\bin\g++.exe" `
    -std=gnu++14 `
    main.cpp `
    Database.cpp `
    PacienteDAO.cpp `
    MedicoDAO.cpp `
    EspecialidadDAO.cpp `
    TurnoDAO.cpp `
    Paciente.cpp `
    Medico.cpp `
    Especialidad.cpp `
    Turno.cpp `
    -o turnos_medicos_mysql.exe `
    -I"C:\Users\Admin\Desktop\raylib\raylib-6.0_win64_mingw-w64\include" `
    -L"C:\Users\Admin\Desktop\raylib\raylib-6.0_win64_mingw-w64\lib" `
    -lraylib `
    -lodbc32 `
    -lopengl32 `
    -lgdi32 `
    -lwinmm
