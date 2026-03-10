#!/bin/bash

# Pastas onde vamos aplicar a limpeza
TARGETS="launcher/   limperza.sh*  nux/  NuxCore/      panel/      UnityCore/   unity-shared/ dash/ launcher_/  Nux/  NuxGraphics/  resources/  UnityCore_/  unity-standalone/"

echo "1. Cortando o cordão umbilical com o X11 e GLES (unifdef)..."
# -m modifica o ficheiro in-place.
# -UUSE_X11 remove todos os blocos #ifdef USE_X11 e mantém o #else se existir.S
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec unifdef -m -UUSE_X11 -UUSE_GLES {} \;

echo "2. Destruindo as macros legadas do Nux (sed)..."
# Usamos regex para encontrar NUX_DECLARE...(...) e apagar a linha ou o bloco
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i -E 's/NUX_DECLARE_OBJECT_TYPE\([^)]+\);?//g' {} \;
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i -E 's/NUX_IMPLEMENT_OBJECT_TYPE\([^)]+\);?//g' {} \;
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i -E 's/NUX_DECLARE_GLOBAL_OBJECT_TYPE\([^)]+\);?//g' {} \;

echo "3. Convertendo o RTTI antigo para C++ moderno..."
# Substitui type_cast e ExactCast pelo dynamic_cast padrão do C++
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i 's/nux::type_cast/dynamic_cast/g' {} \;
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i 's/nux::ExactCast/dynamic_cast/g' {} \;
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i 's/ExactCast/dynamic_cast/g' {} \;

echo "4. Purgando os #includes do X11 que sobraram..."
# Apaga qualquer linha que comece com #include <X11/
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i '/#include <X11\//d' {} \;

echo "5. Removendo referências a shaders antigos..."
find $TARGETS -type f \( -name "*.cpp" -o -name "*.h" \) -exec sed -i '/#include <NuxGraphics\/IOpenGLAsmShader.h>/d' {} \;

echo "Limpeza concluída! Bem-vindo ao C++ moderno."
