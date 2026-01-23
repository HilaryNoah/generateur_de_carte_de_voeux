import os
import subprocess
import sys

# --- CONFIGURATION ---
COMPILER = "g++"  # ou "clang++"
TARGET = "build/CardGenerator"
FLAGS = "-std=c++17 -Wall -Wextra -g"

# Dossiers d'inclusion
INCLUDES = [
    "include",
    "include/core",
    "include/graphics",
    "include/ui",
    "lib/imgui",
    "lib/imgui/backends",
    "lib/SDL3" # Ajuste si le chemin est différent
]

# Bibliothèques à lier
LIBS = ["-lSDL3", "-lSDL3_image", "-lSDL3_ttf"] 
LIB_DIRS = ["-Llib/SDL3/lib"] # Ajuste selon ton installation

# --- COLLECTE DES FICHIERS SOURCES ---
def get_sources():
    sources = []
    # 1. Tes fichiers sources
    for root, dirs, files in os.walk("src"):
        for file in files:
            if file.endswith(".cpp"):
                sources.append(os.path.join(root, file))
    
    # 2. Fichiers ImGui (Core + Backends SDL3)
    imgui_path = "lib/imgui"
    imgui_srcs = [
        "imgui.cpp", "imgui_draw.cpp", "imgui_widgets.cpp", 
        "imgui_tables.cpp", "imgui_demo.cpp",
        "backends/imgui_impl_sdl3.cpp",
        "backends/imgui_impl_sdlrenderer3.cpp"
    ]
    for src in imgui_srcs:
        full_path = os.path.join(imgui_path, src)
        if os.path.exists(full_path):
            sources.append(full_path)
    
    return sources

def build():
    if not os.path.exists("build"):
        os.makedirs("build")

    sources = get_sources()
    include_cmd = " ".join([f"-I{d}" for d in INCLUDES])
    source_cmd = " ".join(sources)
    
    # Construction de la commande finale
    command = f"{COMPILER} {FLAGS} {include_cmd} {source_cmd} -o {TARGET} {' '.join(LIB_DIRS)} {' '.join(LIBS)}"
    
    print(f"🚀 Compilation en cours...")
    print(f"Fichiers détectés : {len(sources)}")
    
    result = subprocess.run(command, shell=True)
    
    if result.returncode == 0:
        print(f"✅ Compilation réussie ! Exécutable : {TARGET}")
    else:
        print(f"❌ Échec de la compilation.")

if __name__ == "__main__":
    build()