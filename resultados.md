# Análise de Desempenho dos Algoritmos de Ordenação - ANDRE YOSHIAKI

## Resultados Completos

| Algoritmo | Tipo | Tamanho | Tempo (s) | Status |
|-----------|------|---------|-----------|--------|
| Insertion Sort | Aleatório | 100 | 0.000000 | ✓ |
| Insertion Sort | Aleatório | 500 | 0.000000 | ✓ |
| Insertion Sort | Aleatório | 1000 | 0.000000 | ✓ |
| Insertion Sort | Aleatório | 5000 | 0.003000 | ✓ |
| Insertion Sort | Aleatório | 10000 | 0.005000 | ✓ |
| Insertion Sort | Aleatório | 50000 | --- | SKIP |
| Insertion Sort | Crescente | 100 | 0.000000 | ✓ |
| Insertion Sort | Crescente | 500 | 0.000000 | ✓ |
| Insertion Sort | Crescente | 1000 | 0.000000 | ✓ |
| Insertion Sort | Crescente | 5000 | 0.000000 | ✓ |
| Insertion Sort | Crescente | 10000 | 0.000000 | ✓ |
| Insertion Sort | Crescente | 50000 | --- | SKIP |
| Insertion Sort | Decrescente | 100 | 0.000000 | ✓ |
| Insertion Sort | Decrescente | 500 | 0.000000 | ✓ |
| Insertion Sort | Decrescente | 1000 | 0.000000 | ✓ |
| Insertion Sort | Decrescente | 5000 | 0.003000 | ✓ |
| Insertion Sort | Decrescente | 10000 | 0.010000 | ✓ |
| Insertion Sort | Decrescente | 50000 | --- | SKIP |
| Merge Sort | Aleatório | 100 | 0.000000 | ✓ |
| Merge Sort | Aleatório | 500 | 0.000000 | ✓ |
| Merge Sort | Aleatório | 1000 | 0.000000 | ✓ |
| Merge Sort | Aleatório | 5000 | 0.001000 | ✓ |
| Merge Sort | Aleatório | 10000 | 0.001000 | ✓ |
| Merge Sort | Aleatório | 50000 | 0.008000 | ✓ |
| Merge Sort | Crescente | 100 | 0.000000 | ✓ |
| Merge Sort | Crescente | 500 | 0.000000 | ✓ |
| Merge Sort | Crescente | 1000 | 0.001000 | ✓ |
| Merge Sort | Crescente | 5000 | 0.000000 | ✓ |
| Merge Sort | Crescente | 10000 | 0.001000 | ✓ |
| Merge Sort | Crescente | 50000 | 0.006000 | ✓ |
| Merge Sort | Decrescente | 100 | 0.000000 | ✓ |
| Merge Sort | Decrescente | 500 | 0.000000 | ✓ |
| Merge Sort | Decrescente | 1000 | 0.000000 | ✓ |
| Merge Sort | Decrescente | 5000 | 0.000000 | ✓ |
| Merge Sort | Decrescente | 10000 | 0.001000 | ✓ |
| Merge Sort | Decrescente | 50000 | 0.005000 | ✓ |
| Quick Sort | Aleatório | 100 | 0.000000 | ✓ |
| Quick Sort | Aleatório | 500 | 0.000000 | ✓ |
| Quick Sort | Aleatório | 1000 | 0.000000 | ✓ |
| Quick Sort | Aleatório | 5000 | 0.000000 | ✓ |
| Quick Sort | Aleatório | 10000 | 0.000000 | ✓ |
| Quick Sort | Aleatório | 50000 | 0.002000 | ✓ |
| Quick Sort | Crescente | 100 | 0.000000 | ✓ |
| Quick Sort | Crescente | 500 | 0.000000 | ✓ |
| Quick Sort | Crescente | 1000 | 0.000000 | ✓ |
| Quick Sort | Crescente | 5000 | 0.000000 | ✓ |
| Quick Sort | Crescente | 10000 | 0.000000 | ✓ |
| Quick Sort | Crescente | 50000 | 0.000000 | ✓ |
| Quick Sort | Decrescente | 100 | 0.000000 | ✓ |
| Quick Sort | Decrescente | 500 | 0.000000 | ✓ |
| Quick Sort | Decrescente | 1000 | 0.000000 | ✓ |
| Quick Sort | Decrescente | 5000 | 0.000000 | ✓ |
| Quick Sort | Decrescente | 10000 | 0.001000 | ✓ |
| Quick Sort | Decrescente | 50000 | 0.001000 | ✓ |

## Análise por Algoritmo

### Insertion Sort

- **Complexidade:** O(n²) no pior caso
- **Melhor para:** Vetores pequenos ou quase ordenados
- **Observações:** Desempenho degradado significativamente com vetores grandes

### Merge Sort

- **Complexidade:** O(n log n) em todos os casos
- **Melhor para:** Vetores grandes, quando estabilidade é importante
- **Observações:** Desempenho consistente independente da ordem inicial

### Quick Sort

- **Complexidade:** O(n log n) no caso médio, O(n²) no pior caso
- **Melhor para:** Vetores grandes com dados aleatórios
- **Observações:** Geralmente o mais rápido na prática para dados aleatórios

## Conclusões

1. Para vetores pequenos (n < 1000), o Insertion Sort pode ser competitivo
2. Para vetores grandes, Merge Sort e Quick Sort são significativamente mais rápidos
3. Quick Sort tende a ser o mais rápido para dados aleatórios
4. Merge Sort tem desempenho mais previsível em todos os casos
5. A ordem inicial dos dados afeta significativamente o desempenho do Insertion Sort
