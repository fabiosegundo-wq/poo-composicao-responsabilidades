# Diagrama da estação meteorológica

O diagrama corresponde ao código entregue em `include/`, `src/*.cpp` e `src/*.py`.

```mermaid
classDiagram
    class SensorTemperatura {
        -tag_: string
        -valor_: double
        +SensorTemperatura(tag, valorInicial)
        +atualizar(valor) bool
        +valor() double
        +tag() string
    }
    class AlarmeTermico {
        -ligado_: bool
        +avaliar(temperatura) void
        +estaLigado() bool
    }
    class EstacaoMeteorologica {
        -sensor_: SensorTemperatura
        -alarme_: AlarmeTermico
        +EstacaoMeteorologica(tag, temperaturaInicial)
        +registrarTemperatura(temperatura) bool
        +temperatura() double
        +alarmeLigado() bool
    }
    EstacaoMeteorologica "1" *-- "1" SensorTemperatura : possui
    EstacaoMeteorologica "1" *-- "1" AlarmeTermico : possui
```

## Leitura do diagrama

- **Composição (losango preenchido do lado da estação):** a estação cria o sensor e o alarme no
  próprio construtor e eles deixam de existir com ela. Em C++ as partes são membros por valor;
  em Python são criadas em `__init__` e só a estação guarda a referência.
- **Multiplicidade 1 nas duas pontas:** cada estação tem exatamente um sensor e um alarme, e cada
  parte pertence a uma única estação.
- **Sem relação entre sensor e alarme:** o sensor não conhece o alarme e o alarme não conhece a
  faixa do sensor. Quem coordena as duas partes é a estação.
- **Responsabilidades:**
  - `SensorTemperatura` valida a faixa `-50..80 °C` e guarda a última leitura aceita;
  - `AlarmeTermico` guarda o estado e aplica a histerese (liga acima de 45 °C, desliga abaixo
    de 40 °C, preserva o estado entre 40 e 45 °C);
  - `EstacaoMeteorologica` encaminha a leitura ao sensor e só avalia o alarme quando a leitura é
    aceita.
- **Interface pública:** em Python, `valor`, `tag`, `ligado`, `temperatura` e `alarme_ligado` são
  `@property` somente de leitura, equivalentes aos métodos `const` do C++.

## Sequência de `registrarTemperatura`

```mermaid
sequenceDiagram
    participant C as main
    participant E as EstacaoMeteorologica
    participant S as SensorTemperatura
    participant A as AlarmeTermico
    C->>E: registrarTemperatura(46)
    E->>S: atualizar(46)
    S-->>E: true
    E->>A: avaliar(46)
    E-->>C: true
    C->>E: registrarTemperatura(81)
    E->>S: atualizar(81)
    S-->>E: false
    E-->>C: false (alarme não é avaliado)
```
