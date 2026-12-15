# Registro de uso de IA

Para cada uso, registre:

- pedido feito ao agente;
- sugestão aceita ou rejeitada;
- alteração realizada pelo estudante;
- justificativa técnica.

Se não usar IA, declare isso explicitamente.

## Registros

A versão Python de `AlarmeTermico.avaliar` e de `EstacaoMeteorologica.registrar_temperatura` foi
escrita por mim em 02/10/2026 e tinha ficado sem commit num clone local. Ela foi reaproveitada sem
mudança de lógica.

| Data e ferramenta | Pedido | Sugestão aceita ou rejeitada | Alteração realizada pelo estudante | Justificativa técnica |
|---|---|---|---|---|
| 15/12/2026, Claude Code (Claude Opus 5.5) | Completar o checkpoint 01 em C++ seguindo a versão Python | Aceita: `avaliar` com limites estritos (`> 45` liga, `< 40` desliga) e nenhuma ação entre 40 e 45 | Conferência de 40 e 45 como fronteiras que preservam o estado; `make test ETAPA=01` | Dois limiares distintos evitam que o alarme oscile perto de um único limite |
| 15/12/2026, Claude Code (Claude Opus 5.5) | Completar `registrarTemperatura` em C++ e o diagrama Mermaid | Aceita: delegar primeiro ao sensor e só avaliar o alarme se a leitura for aceita; losango preenchido do lado da estação com multiplicidade 1 nas duas partes | Comparação do diagrama com os cabeçalhos; `make test ETAPA=02` local e na CI | O sensor é quem conhece a faixa válida; a estação não duplica o estado das partes nem as expõe |
