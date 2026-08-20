### PASSO 1 — Identificar os estados



"Quais são as situações possíveis do sistema?"

Exemplo:

S = {Sol, Nublado, Chuva}


### PASSO 2 — Definir as transições


"Qual a chance de sair ou não de um estado para o outro"

Monte algo assim:


| De / Para | Sol | Nublado	| Chuva |
|-----------|-----|---------|-------|
| Sol       | 0,7 |   0,2   |  0,1  |
| Nublado   | 0,3 |   0,5   |  0,2  |
| Chuva     | 0,4 |   0,3   |  0,3  |

Cada linha é o estado atual

Cada coluna é um possível próximo estado


PASSO 3 — Conferir as probabilidades

Cada linha:

`soma = 1`

Se alguma linha der:
```
0,4 + 0,3 + 0,1 = 0,8
0,5 + 0,5 + 0,3 = 1,3
```

tem alguma coisa errada.

### PASSO 4 — Montar a matriz


```
|  0,7   0,2   0,1  |
|  0,3   0,5   0,2  | = P
|  0,4   0,3   0,3  |
```

### PASSO 5 — Definir o estado inicial

Por exemplo:

Começamos em Sol

Então:


```
|  1   0   0  | = v0
```

Ou, se houver uma distribuição:

```
Sol = 50%
Nublado = 30%
Chuva = 20%

|  0.5   0.3   0.2  | = v0
```

### PASSO 6 — Se quiser saber o próximo estado
```
v1 = v0 * P
```

### PASSO 7 — Se quiser saber depois de n passos


```
vn = v0 * P^n
```
