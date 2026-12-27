# Aula 03: Limiarização e filtragem

Notas de estudo reescritas a partir da aula do Prof. Dr. Fábio Augusto M. Cappabianco
(Visão Computacional, PPG-CC 2026.1). Os exemplos numéricos são destas notas.

**Conteúdo**

1. [Limiarização](#1-limiarização)
2. [Limiar de Otsu](#2-limiar-de-otsu)
3. [Filtragem espacial e convolução](#3-filtragem-espacial-e-convolução)
4. [Filtros de suavização](#4-filtros-de-suavização)
5. [Filtros de realce](#5-filtros-de-realce)
6. [Otsu com informação de bordas](#6-otsu-com-informação-de-bordas)
7. [Exercícios](#7-exercícios)
8. [Revisão](#8-revisão)

**Notação:** $f$ é a imagem de entrada, $g$ é a de saída, $w$ é o núcleo do filtro e
$L$ é o número de níveis de cinza (256 em uma imagem de 8 bits).

---

## 1. Limiarização

Limiarizar é separar os pixels em grupos pela intensidade. É a forma mais simples de
segmentar uma imagem: objeto de um lado, fundo do outro.

**Um limiar** separa duas classes:

```math
g(x,y) = \begin{cases} 1 & \text{se } f(x,y) > T \\ 0 & \text{caso contrário} \end{cases}
```

**Dois limiares** separam três classes:

```math
g(x,y) = \begin{cases} L_1 & \text{se } f(x,y) > T_2 \\ L_2 & \text{se } T_1 < f(x,y) \le T_2 \\ L_3 & \text{se } f(x,y) \le T_1 \end{cases}
```

O histograma mostra se a ideia vai funcionar. Dois picos com um vale entre eles
indicam que um limiar dentro do vale separa bem as classes.

### O que atrapalha

| Problema | Efeito no histograma | O que ajuda |
|---|---|---|
| Ruído | Alarga os picos, até que eles se juntam e o vale some | Suavizar antes de limiarizar |
| Iluminação desigual | Mistura as classes: o fundo claro fica igual ao objeto escuro | Corrigir a iluminação, ou usar um limiar por região |

Nos dois casos, trocar o valor de $T$ não resolve, porque nenhum limiar único separa
as classes.

### Limiar global iterativo

Um método simples para encontrar $T$ automaticamente:

1. Escolha um valor inicial para $T$. A média da imagem é uma boa opção.
2. Separe os pixels em dois grupos, $G_1$ e $G_2$, usando $T$.
3. Calcule as médias $m_1$ e $m_2$ dos dois grupos.
4. Atualize o limiar: $T = \frac{1}{2}(m_1 + m_2)$.
5. Repita os passos 2 a 4 até que $T$ mude menos que um valor $\Delta$.

Ele funciona bem quando o histograma tem um vale claro.

---

## 2. Limiar de Otsu

O método de Otsu testa todos os limiares possíveis e escolhe o que deixa as duas
classes **mais distantes entre si**. Ele usa só o histograma, então o custo da busca
não depende do tamanho da imagem.

### Grandezas

O histograma normalizado dá $p_i$, a probabilidade de um pixel ter a intensidade $i$.
Um limiar $k$ cria as classes $C_1$ (de $0$ a $k$) e $C_2$ (de $k+1$ a $L-1$).

| Grandeza | Fórmula |
|---|---|
| Probabilidade de cada classe | $P_1(k) = \sum_{i=0}^{k} p_i$ e $P_2(k) = 1 - P_1(k)$ |
| Média acumulada até $k$ | $m(k) = \sum_{i=0}^{k} i\,p_i$ |
| Média de cada classe | $m_1(k) = \frac{m(k)}{P_1(k)}$ e $m_2(k) = \frac{m_G - m(k)}{P_2(k)}$ |
| Média global | $m_G = \sum_{i=0}^{L-1} i\,p_i = P_1 m_1 + P_2 m_2$ |
| Variância global | $\sigma_G^2 = \sum_{i=0}^{L-1} (i - m_G)^2\,p_i$ |

### O que maximizar

A variância **entre** as classes cresce quando as médias se afastam e quando as duas
classes têm tamanhos parecidos:

```math
\sigma_B^2 = P_1 (m_1 - m_G)^2 + P_2 (m_2 - m_G)^2 = P_1 P_2 (m_1 - m_2)^2
```

A forma mais barata de calcular usa só valores acumulados:

```math
\sigma_B^2(k) = \frac{[\,m_G P_1(k) - m(k)\,]^2}{P_1(k)\,[1 - P_1(k)]}
```

O limiar ótimo $k^*$ é o que maximiza $\sigma_B^2(k)$. Se houver empate, use a média
dos valores empatados.

A **separabilidade** mede a qualidade do resultado, entre 0 e 1. Quanto mais perto
de 1, mais fácil é separar a imagem em duas classes:

```math
\eta(k^*) = \frac{\sigma_B^2(k^*)}{\sigma_G^2}
```

### Passo a passo

1. Calcule o histograma normalizado.
2. Acumule $P_1(k)$ e $m(k)$ para todos os valores de $k$.
3. Calcule a média global $m_G$.
4. Calcule $\sigma_B^2(k)$ para todos os valores de $k$.
5. Escolha o $k^*$ que maximiza $\sigma_B^2(k)$.
6. Limiarize a imagem em $k^*$.

> **Cuidado:** $\sigma_B^2(k)$ não é definida quando $P_1(k)$ é 0 ou 1, porque uma das
> classes fica vazia. Pule esses valores.

### Exemplo

Uma imagem de 10 pixels, com 6 níveis de cinza:

| Intensidade $i$ | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Pixels | 2 | 3 | 1 | 0 | 2 | 2 |

Aqui, $m_G = 2{,}3$ e $\sigma_G^2 = 3{,}61$.

| $k$ | $P_1$ | $m_1$ | $m_2$ | $\sigma_B^2$ | $\eta$ |
|---|---|---|---|---|---|
| 0 | 0,2 | 0,000 | 2,875 | 1,322 | 0,366 |
| 1 | 0,5 | 0,600 | 4,000 | 2,890 | 0,801 |
| **2** | 0,6 | 0,833 | 4,500 | **3,227** | **0,894** |
| **3** | 0,6 | 0,833 | 4,500 | **3,227** | **0,894** |
| 4 | 0,8 | 1,625 | 5,000 | 1,822 | 0,505 |

Os valores 2 e 3 empatam, porque nenhum pixel tem intensidade 3. A média dá
$k^* = 2{,}5$. O limiar caiu no vale do histograma, como esperado.

**No OpenCV:** `cv::threshold()` com `cv::THRESH_BINARY | cv::THRESH_OTSU`. O valor de
retorno é o limiar encontrado.

---

## 3. Filtragem espacial e convolução

Um filtro espacial calcula cada pixel de saída a partir da **vizinhança** do pixel de
entrada. Uma janela pequena, também chamada de núcleo (*kernel*), percorre a imagem.
Em geral, ela é quadrada e tem tamanho ímpar, para ter um pixel central.

Para um núcleo de tamanho $(2a+1) \times (2b+1)$:

```math
g(x,y) = \sum_{s=-a}^{a} \sum_{t=-b}^{b} w(s,t)\, f(x+s,\, y+t)
```

Em palavras: multiplique cada peso pelo pixel que está embaixo dele e some tudo.

| Operação | Como combina os pixels | Tipo |
|---|---|---|
| Soma dos produtos | $\sum w \cdot f$ | Linear |
| Máximo dos produtos | $\max(w \cdot f)$ | Não linear |

### Correlação ou convolução?

A fórmula acima, usada na aula, é a **correlação**. Na definição matemática de
convolução, o núcleo é girado em 180°:

```math
(w * f)(x,y) = \sum_{s=-a}^{a} \sum_{t=-b}^{b} w(s,t)\, f(x-s,\, y-t)
```

- Em núcleos simétricos, como a média, o gaussiano e o laplaciano, o resultado é igual.
- Em núcleos antissimétricos, como o de Sobel, o sinal do resultado se inverte.

Em processamento de imagens, é comum chamar as duas de convolução.
**No OpenCV**, `cv::filter2D()` calcula a correlação.

### O que fazer na borda

Perto da borda, parte da janela fica fora da imagem.

| Estratégia | Consequência |
|---|---|
| Preencher com zeros (*padding*) | Mantém o tamanho, mas escurece a borda na suavização |
| Ignorar as posições incompletas | Não inventa valores, mas perde uma faixa de $a$ ou $b$ pixels |
| Replicar ou espelhar a borda | Mantém o tamanho e evita o escurecimento |

**No OpenCV:** `cv::copyMakeBorder()` cria a borda. O último parâmetro de muitos
filtros, `borderType`, escolhe a estratégia.

---

## 4. Filtros de suavização

A suavização reduz ruído e detalhes finos. Ela é útil para isolar objetos grandes,
fechar pequenas falhas em linhas e preparar a imagem para a limiarização.

### Filtros lineares (passa-baixas)

O pixel recebe uma média da vizinhança. A operação se parece com uma integral:
variações rápidas se cancelam. O preço é que as **bordas também ficam borradas**.

**Média** e **média ponderada** de tamanho 3 × 3:

```math
\frac{1}{9}\begin{bmatrix} 1 & 1 & 1 \\ 1 & 1 & 1 \\ 1 & 1 & 1 \end{bmatrix}
\qquad
\frac{1}{16}\begin{bmatrix} 1 & 2 & 1 \\ 2 & 4 & 2 \\ 1 & 2 & 1 \end{bmatrix}
```

- A média ponderada dá mais peso ao centro, então borra menos. Seus pesos são
  potências de 2, o que permite trocar multiplicações por deslocamentos de bits.
- Os pesos somam 1. Assim, o brilho médio da imagem não muda.

**Gaussiano:** os pesos caem suavemente com a distância ao centro. O parâmetro
$\sigma$ controla essa queda:

```math
w(s,t) = \frac{1}{2\pi\sigma^2}\; e^{-\frac{s^2+t^2}{2\sigma^2}}
```

Depois de calcular os pesos, divida todos pela soma deles, para que somem 1. O
tamanho da janela deve acompanhar $\sigma$: se ela for pequena demais, corta a curva,
e o filtro se aproxima de uma média simples.

**Efeito do tamanho da janela:** objetos menores que a janela tendem a se misturar com
o fundo. Por isso, uma janela grande seguida de uma limiarização seleciona só os
objetos grandes.

### Filtros não lineares

Em vez de somar, eles escolhem um valor da vizinhança.

| Filtro | Valor escolhido | Efeito típico |
|---|---|---|
| Mediana | O do meio, depois de ordenar | Remove ruído sal e pimenta e preserva bordas |
| Moda | O mais frequente | Cria regiões uniformes |
| Máximo | O maior | Remove pontos escuros e aumenta regiões claras |
| Mínimo | O menor | Remove pontos claros e aumenta regiões escuras |

Para ruído impulsivo, a mediana funciona melhor que a média, mesmo com uma janela
menor. Em troca, costuma ser mais lenta para o mesmo tamanho.

### Exemplo: por que a mediana vence o ruído impulsivo

O pixel central, 255, é ruído:

```math
\begin{bmatrix} 10 & 10 & 11 \\ 12 & 255 & 10 \\ 11 & 12 & 10 \end{bmatrix}
```

| Filtro | Resultado | Comentário |
|---|---|---|
| Média | 37,9 | O ruído contamina o resultado |
| Mediana | 11 | O ruído vai para o fim da lista ordenada e não influencia |
| Moda | 10 | O ruído aparece uma vez só e perde |

**No OpenCV**

| Filtro | Função |
|---|---|
| Média | `cv::blur()` |
| Gaussiano | `cv::GaussianBlur()` |
| Mediana | `cv::medianBlur()` |
| Máximo e mínimo | `cv::dilate()` e `cv::erode()` |
| Moda | Não há função pronta |

---

## 5. Filtros de realce

O realce destaca as mudanças de intensidade: bordas, linhas e detalhes. Se suavizar se
parece com integrar, realçar se parece com **derivar**. São filtros passa-altas, e o
preço é que eles **também realçam o ruído**.

### Derivadas em uma dimensão

Em uma imagem, a menor distância é um pixel, então a derivada vira uma diferença:

```math
\frac{\partial f}{\partial x} = f(x+1) - f(x)
\qquad
\frac{\partial^2 f}{\partial x^2} = f(x+1) + f(x-1) - 2f(x)
```

Um perfil com uma rampa e um degrau:

| $x$ | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $f$ | 5 | 5 | 5 | 4 | 3 | 2 | 1 | 1 | 1 | 6 | 6 | 6 |
| 1ª derivada | 0 | 0 | −1 | −1 | −1 | −1 | 0 | 0 | 5 | 0 | 0 | |
| 2ª derivada | | 0 | −1 | 0 | 0 | 0 | 1 | 0 | 5 | −5 | 0 | |

| Região | 1ª derivada | 2ª derivada |
|---|---|---|
| Constante | Zero | Zero |
| Ao longo da rampa | Diferente de zero | Zero |
| Início e fim da rampa | Muda de valor | Diferente de zero, com sinais opostos |
| Degrau | Uma resposta | Duas respostas, com sinais opostos |

Conclusões:

- A 1ª derivada produz bordas **grossas** em rampas.
- A 2ª derivada produz bordas **finas e duplas**. A troca de sinal entre as duas
  respostas, o cruzamento por zero, localiza a borda.
- A 2ª derivada realça mais os detalhes finos e, por isso, também mais ruído.

### Laplaciano (2ª derivada)

É a soma das segundas derivadas nas duas direções:

```math
\nabla^2 f = \frac{\partial^2 f}{\partial x^2} + \frac{\partial^2 f}{\partial y^2}
= f(x+1,y) + f(x-1,y) + f(x,y+1) + f(x,y-1) - 4f(x,y)
```

Núcleos com 4 e com 8 vizinhos:

```math
\begin{bmatrix} 0 & 1 & 0 \\ 1 & -4 & 1 \\ 0 & 1 & 0 \end{bmatrix}
\qquad
\begin{bmatrix} 1 & 1 & 1 \\ 1 & -8 & 1 \\ 1 & 1 & 1 \end{bmatrix}
```

Os pesos somam zero, então a resposta em uma região constante é zero. O núcleo com 8
vizinhos inclui as diagonais e realça mais.

Para **aguçar** a imagem, combine o laplaciano com a original:

```math
g(x,y) = f(x,y) + c\,\nabla^2 f(x,y)
```

> **Cuidado com o sinal:** se o centro do núcleo é negativo, use $c = -1$. Se é
> positivo, use $c = 1$. Com o sinal trocado, a imagem fica borrada.

Para apenas **ver** o laplaciano, que tem valores negativos, some uma constante, de
modo que o zero apareça como cinza médio.

### Máscara de nitidez (*unsharp*) e alto reforço

1. Borre a imagem, para obter $\bar{f}$.
2. Subtraia, para ficar só com os detalhes: $g_{mask}(x,y) = f(x,y) - \bar{f}(x,y)$.
3. Some os detalhes de volta: $g(x,y) = f(x,y) + k\,g_{mask}(x,y)$.

| Valor de $k$ | Nome |
|---|---|
| $k = 1$ | Máscara de nitidez |
| $k > 1$ | Alto reforço (*high-boost*) |

O alto reforço também pode ser feito com um único núcleo, em que $A \ge 1$ controla
quanto da imagem original é mantido:

```math
\frac{1}{9}\begin{bmatrix} -1 & -1 & -1 \\ -1 & 9A-1 & -1 \\ -1 & -1 & -1 \end{bmatrix}
```

Esse núcleo calcula $A\,f - \bar{f}$, em que $\bar{f}$ é a média 3 × 3.

### Gradiente (1ª derivada)

O gradiente é um vetor que aponta para onde a intensidade **mais cresce**, ou seja, do
escuro para o claro:

```math
\nabla f = \begin{bmatrix} g_x \\ g_y \end{bmatrix}
= \begin{bmatrix} \partial f / \partial x \\ \partial f / \partial y \end{bmatrix}
```

| Grandeza | Fórmula | Significado |
|---|---|---|
| Magnitude | $M = \sqrt{g_x^2 + g_y^2}$ | Força da borda |
| Magnitude aproximada | $M \approx \lvert g_x \rvert + \lvert g_y \rvert$ | Mais rápida, sem raiz quadrada |
| Direção | $\theta = \text{atan2}(g_y, g_x)$ | Ângulo do vetor, **perpendicular** à borda |

As componentes $g_x$ e $g_y$ mudam se a imagem girar, mas a magnitude exata não muda.
Com núcleos discretos, essa invariância só vale para rotações de 90°.

**Núcleos de Roberts** (2 × 2, sem pixel central):

```math
\begin{bmatrix} -1 & 0 \\ 0 & 1 \end{bmatrix}
\qquad
\begin{bmatrix} 0 & -1 \\ 1 & 0 \end{bmatrix}
```

**Núcleos de Sobel** (3 × 3, com peso maior no centro, o que suaviza um pouco o ruído):

```math
\begin{bmatrix} -1 & -2 & -1 \\ 0 & 0 & 0 \\ 1 & 2 & 1 \end{bmatrix}
\qquad
\begin{bmatrix} -1 & 0 & 1 \\ -2 & 0 & 2 \\ -1 & 0 & 1 \end{bmatrix}
```

O primeiro núcleo de Sobel mede a variação **vertical**, então responde a bordas
horizontais. O segundo mede a variação **horizontal** e responde a bordas verticais.

> **Cuidado com os eixos:** nos slides, $x$ é a linha (para baixo) e $y$ é a coluna.
> No OpenCV é o contrário: $x$ é a coluna, e $y$ é a linha, para baixo. O primeiro
> núcleo é o $g_x$ dos slides, mas é o `dy` de `cv::Sobel()`.

**No OpenCV**

| Operação | Função |
|---|---|
| Sobel | `cv::Sobel()` |
| Laplaciano | `cv::Laplacian()` |
| Magnitude e direção | `cv::magnitude()` e `cv::phase()` |
| Núcleo qualquer | `cv::filter2D()` |

> **Cuidado com o tipo:** derivadas têm valores negativos. Use uma saída `CV_32F` ou
> `CV_64F`. Com `CV_8U`, os negativos viram zero, e metade das bordas desaparece.

---

## 6. Otsu com informação de bordas

Quando o objeto é muito pequeno, ele quase não aparece no histograma, e o método de
Otsu falha. A solução é montar o histograma só com os pixels **perto das bordas**, onde
há quantidades parecidas de objeto e de fundo.

1. Suavize a imagem.
2. Calcule a magnitude do gradiente ou o laplaciano.
3. Selecione os pontos mais fortes e os vizinhos deles.
4. Monte o histograma só com esses pixels da imagem.
5. Calcule o limiar de Otsu desse histograma.
6. Use esse limiar na **imagem inteira**.

As técnicas da aula também se combinam. Um exemplo é o realce de uma imagem médica
escura e ruidosa: o laplaciano traz os detalhes finos, e o gradiente suavizado serve de
máscara, para que o realce aja nas bordas e não no ruído do fundo.

---

## 7. Exercícios

Os enunciados estão resumidos. As perguntas ajudam a começar e não são a solução.

### Exercício 1: busca por padrão

Implemente uma convolução que encontre a posição de uma imagem grande mais parecida com
uma janela dada, e imprima essa posição. Mostre uma região de 50 × 50 centralizada nela.
Se a região passar da borda, complete com pixels pretos.

- A soma dos produtos é uma boa medida de semelhança? O que acontece em uma região
  toda branca?
- A posição encontrada é o canto ou o centro da janela?

### Exercício 2: suavização e limiarização

1. Pesquise e implemente o filtro gaussiano.
2. Baixe 100 imagens de células do
   [Cell Image Library](http://www.cellimagelibrary.org/pages/project_20269) e separe
   as células do fundo com limiarização.
3. Use suavização para melhorar o resultado e deixar cada célula com o menor número
   possível de componentes.
4. Compare os filtros de média, mediana e moda, com três tamanhos de janela cada um, em
   todas as imagens.
5. Escolha um filtro para a base e justifique.

Se for preciso um filtro muito grande para ver diferença, reduza as imagens para
256 × 256 pixels.

- Que número mede se o resultado melhorou? Como calculá-lo sem olhar as 100 imagens?
- Menos componentes é sempre melhor? O que acontece se duas células se juntarem?

### Exercício 3: realce e derivadas

Com as mesmas imagens de células:

1. Realce o núcleo e o contorno das células com a 1ª e com a 2ª derivada.
2. Implemente um filtro que realce as direções da 1ª derivada.
3. Use os gradientes das bordas mais fortes para estimar a direção predominante de
   cada imagem: vertical ou horizontal.
4. Mostre a orientação em cada ponto de borda: cinza baixo para escuro → claro e cinza
   alto para claro → escuro.

- Como definir "bordas mais fortes" de um jeito que funcione em imagens diferentes?
- Os ângulos 1° e 359° são quase iguais. O que acontece se você calcular a média deles?
- Um gradiente horizontal indica uma borda horizontal ou vertical?

---

## 8. Revisão

Tente responder antes de abrir.

<details>
<summary>Por que suavizar antes de limiarizar?</summary>

O ruído alarga os picos do histograma e pode esconder o vale. A suavização estreita os
picos, e o limiar volta a separar as classes.
</details>

<details>
<summary>O que o método de Otsu maximiza?</summary>

A variância entre as classes, $\sigma_B^2$. Ela cresce quando as médias das duas classes
se afastam.
</details>

<details>
<summary>Por que os pesos da média somam 1 e os do laplaciano somam 0?</summary>

Em uma região constante, a média deve manter a intensidade. O laplaciano mede variação,
então deve responder zero.
</details>

<details>
<summary>Quando preferir a mediana à média?</summary>

Quando o ruído é impulsivo, como sal e pimenta, ou quando é importante preservar as
bordas.
</details>

<details>
<summary>Qual derivada responde ao longo de toda uma rampa?</summary>

A primeira. A segunda responde só no início e no fim da rampa.
</details>

<details>
<summary>Por que não guardar o resultado do Sobel em 8 bits sem sinal?</summary>

Os valores negativos virariam zero. As bordas de um dos sentidos sumiriam.
</details>

---

## Referências

- F. A. M. Cappabianco. *Visão Computacional, Aula 03: Limiarização e Filtragem*. Slides
  da disciplina, 2026.
- R. C. Gonzalez e R. E. Woods. *Digital Image Processing*. Capítulos sobre filtragem
  espacial e segmentação.
- [Documentação do OpenCV: Image Filtering](https://docs.opencv.org/4.x/d4/d86/group__imgproc__filter.html)
- [Documentação do OpenCV: Image Thresholding](https://docs.opencv.org/4.x/d7/d4d/tutorial_py_thresholding.html)
