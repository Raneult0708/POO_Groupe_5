cmake_minimum_required(VERSION 3.12)

# Nom du projet
project(Groupe_5 CXX)

# Standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Les dossiers include/
include_directories(include)

# Recherche automatique de tous les .cpp dans src/
file(GLOB_RECURSE SOURCES
    "src/*.cpp"
)

# Création de l'exécutable
add_executable(Groupe_5 ${SOURCES})
