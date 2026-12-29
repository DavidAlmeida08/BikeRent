# BikeRent

Projeto da UC Algoritmos e Programação do grupo AK.
Licenciatura em Engenharia Informática.
ESTGV - UPV

## Sobre o projeto

A BikeRent é uma aplicação para gerir uma loja de aluguer de bicicletas. A frota inclui bicicletas de vários tipos — BTT, estrada, elétrica e infantil, cada uma identificada por um número e com um dos seguintes estados:

- Disponível
- Alugada
- Em manutenção

Os clientes podem levantar uma bicicleta e devolvê-la mais tarde. O valor do aluguer é calculado com base no tempo de utilização e no tipo de bicicleta.

## Contas personalizadas ao nosso Projeto

Através da fórmula fornecida pelos docentes, foi possível calcular os parâmetros específicos do nosso grupo a partir dos números mecanográficos de cada elemento.

**Cálculo de NN:** NN é o resto da divisão por 100 da média arredondada dos números mecanográficos.

- Média = (35091 + 35092 + 35094) / 3 ≈ 35092,33, que dá **35092**
- NN = 35092 % 100 = **92**

| Parâmetro | Cálculo | Valor | Constante |
| :--- | :--- | :---: | :--- |
| **CAPACIDADE_MAX** | `30 + (NN % 5) × 10 = 30 + 2 × 10` | **50** | `MAX_CAPACITY` |
| **LIMIAR_DIARIO (horas)** | `6 + (NN % 3) = 6 + 2` | **8** | `DAILY_LIMIT` |
| **DESCONTO_LONGA_DURACAO (%)** | `5 + (NN % 4) × 5 = 5 + 0 × 5` | **5** | `LONG_TERM_DISCOUNT` |

## Parâmetros a utilizar

- A frota tem no máximo **50 bicicletas**.
- Alugueres com **menos de 8 horas** são cobrados à hora; com **8 ou mais**, ao dia.
- Alugueres a partir das 4 horas, não excedendo as 7 horas, têm **5%** de desconto.

## Elementos do grupo

- David Almeida — 35094
- Martim Rua — 35092
- Nancy Saúde — 35091

## Ano 

2026
