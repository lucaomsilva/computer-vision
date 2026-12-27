# Tutorial: instalação do g++ e do OpenCV no Fedora Linux

> **Objetivo:** instalar o compilador C++ (g++), as ferramentas básicas de compilação e o OpenCV no Fedora, e verificar a instalação com um programa mínimo.

## Método recomendado

Este tutorial usa o gerenciador de pacotes `dnf` e os repositórios oficiais do Fedora. É a opção mais simples e adequada para um curso introdutório. O OpenCV também pode ser compilado do código-fonte, quando se precisa de recursos específicos ou de uma versão customizada, mas isso não é necessário para começar o curso.

---

### 1. Pré-requisitos

Atualize o sistema antes de começar. Você precisa de permissão para usar `sudo`.

```bash
sudo dnf update -y
```
> **Dica:** se você acabou de instalar o Fedora, reiniciar após a primeira atualização grande pode evitar problemas com bibliotecas e módulos do kernel.

### 2. Instalação do compilador g++ e das ferramentas básicas

Instale o compilador C++ e o `make`. No Fedora, o pacote do compilador C++ é o `gcc-c++`. Ele também instala o linker.

```bash
sudo dnf install gcc-c++ make
```

Também é útil instalar o `CMake` e o `pkg-config`. Eles ajudam a compilar projetos com OpenCV e a localizar automaticamente os cabeçalhos e as bibliotecas.

```bash
sudo dnf install cmake pkg-config
```

#### Verificação do g++

```bash
g++ --version
```

Se um número de versão aparecer (por exemplo, `g++ (GCC) 13.2.1...`), o compilador está instalado.

### 3. Instalação do OpenCV no Fedora

Instale os pacotes prontos dos repositórios do Fedora. Você precisa da biblioteca (`opencv`) e dos arquivos de desenvolvimento (`opencv-devel`), que contêm os cabeçalhos usados na compilação.

```bash
sudo dnf install opencv opencv-devel
```

#### Verificação do OpenCV

```bash
pkg-config --modversion opencv4
```

Se um número de versão aparecer (por exemplo, `4.9.0`), a instalação foi reconhecida.

> **Se der erro no `pkg-config`:** verifique se o pacote `pkg-config` está instalado. Procure o nome correto do OpenCV com `dnf search opencv` ou `pkg-config --list-all | grep opencv`. Nas versões atuais do Fedora, o nome padrão é `opencv4`.

### 4. Teste com um programa mínimo em C++

Crie um arquivo chamado `main.cpp` com o conteúdo abaixo. O programa cria uma imagem verde simples e a exibe em uma janela.

```cpp
#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    // Create a 300x400 image, 3-channel (color), with a green background
    cv::Mat img(300, 400, CV_8UC3, cv::Scalar(0, 255, 0));

    // Check if the image was created
    if (img.empty()) {
        std::cout << "Error: Could not create the image." << std::endl;
        return -1;
    }

    // Display the image in a window
    cv::imshow("OpenCV Test", img);

    // Wait for a key press
    cv::waitKey(0);

    std::cout << "OpenCV is working correctly." << std::endl;
    return 0;
}
```

#### Compilação direta pelo terminal

O `pkg-config` fornece ao compilador e ao linker as flags corretas do OpenCV.

```bash
g++ main.cpp -o teste_opencv $(pkg-config --cflags --libs opencv4)
```

> **Sobre o comando:** a sintaxe `$(...)` executa o `pkg-config` e insere a saída dele no comando `g++`. É a alternativa moderna e mais legível às crases (`` `...` ``).

Se a compilação terminar sem erros, execute o programa:

```bash
./teste_opencv
```

Se uma janela verde com o título "OpenCV Test" abrir, a instalação está funcionando.

### 5. Compilação com CMake

Para projetos com mais de um arquivo, o método recomendado é usar o `CMake`.

1.  Crie um arquivo chamado `CMakeLists.txt` na mesma pasta do `main.cpp`:

    ```cmake
    cmake_minimum_required(VERSION 3.10)
    project(TesteOpenCV)

    find_package(OpenCV REQUIRED)

    add_executable(teste_opencv main.cpp)
    target_link_libraries(teste_opencv ${OpenCV_LIBS})
    ```

2.  Compile o projeto com estes comandos:

    ```bash
    # Cria uma pasta separada para os arquivos de compilação
    mkdir build
    cd build

    # Configura o projeto e gera os Makefiles
    cmake ..

    # Compila o código
    make

    # Executa o programa
    ./teste_opencv
    ```

### 6. Problemas comuns e como resolver

*   **Erro: `fatal error: opencv2/opencv.hpp: No such file or directory`**
    O compilador não encontra os cabeçalhos do OpenCV. O pacote de desenvolvimento não está instalado, ou faltam flags no comando.
    **Solução:** instale com `sudo dnf install opencv-devel` e inclua `$(pkg-config --cflags --libs opencv4)` no comando `g++`.

*   **Erro ao abrir uma janela gráfica (por exemplo, `Gtk-WARNING **: cannot open display:`)**
    Em um ambiente sem interface gráfica (contêiner, servidor ou SSH sem encaminhamento X11), o `imshow` falha, porque não consegue criar a janela.
    **Solução:** teste em uma sessão gráfica local ou configure o encaminhamento X11 na conexão SSH.

*   **Erro: `bash: pkg-config: command not found`**
    **Solução:** `sudo dnf install pkg-config`

*   **Erro: `bash: g++: command not found`**
    **Solução:** `sudo dnf install gcc-c++`

### 7. Resumo dos comandos principais

```bash
# Atualiza o sistema
sudo dnf update -y

# Instala o compilador e as ferramentas de compilação
sudo dnf install gcc-c++ make cmake pkg-config

# Instala o OpenCV e os arquivos de desenvolvimento
sudo dnf install opencv opencv-devel

# Verifica as instalações
g++ --version
pkg-config --modversion opencv4

# Compila e executa o programa de teste
g++ main.cpp -o teste_opencv $(pkg-config --cflags --libs opencv4)
./teste_opencv
```

### 8. Referências

As instruções deste tutorial são baseadas na documentação oficial do Fedora e do OpenCV.

*   OpenCV Documentation - Installation in Linux
*   OpenCV Documentation - Using OpenCV with gcc and CMake
*   Fedora Developer Portal
