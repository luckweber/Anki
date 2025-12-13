# Configuração do Cursor para Desenvolvimento RTS

## Como Adicionar o Repositório de Referência

O repositório [ue4-rts](https://github.com/npruehs/ue4-rts/tree/feature/ue5/Source/RTSProject) é uma excelente referência para desenvolvimento RTS. Aqui estão as formas de incluí-lo:

### Opção 1: Usar como Contexto no Cursor (Recomendado)

1. **Através do Chat do Cursor:**
   - Quando fizer perguntas, mencione: "Consulte o repositório https://github.com/npruehs/ue4-rts/tree/feature/ue5/Source/RTSProject"
   - O Cursor pode acessar informações públicas do GitHub

2. **Adicionar ao Contexto da Conversa:**
   - Use `@` no chat e mencione o repositório
   - Ou inclua links específicos quando necessário

### Opção 2: Clonar Localmente (Para Referência Direta)

Se quiser ter o código localmente para referência:

```bash
# Clonar o repositório em uma pasta separada
cd "C:\Users\Thiago\Documents\Unreal Projects"
git clone https://github.com/npruehs/ue4-rts.git RTS-Reference
cd RTS-Reference
git checkout feature/ue5
```

Depois, você pode referenciar arquivos específicos quando necessário.

### Opção 3: Usar o Arquivo .cursorrules

O arquivo `.cursorrules` já foi criado com referências ao repositório. O Cursor usará essas informações automaticamente durante o desenvolvimento.

## Sistemas Relevantes do ue4-rts para Kenshi-Style RTS

### 1. Sistema de AI e Comandos
- **Localização**: `Source/RTSProject/RealTimeStrategy/Public/AI/`
- **Relevância**: Sistema completo de comandos (mover, atacar, seguir, patrulhar)
- **Uso**: Referência para implementar comandos de AI mais complexos

### 2. Sistema de Seleção
- **Localização**: `Source/RTSProject/RealTimeStrategy/Public/Player/`
- **Relevância**: Seleção de unidades, box selection, control groups
- **Uso**: Melhorar sistema de seleção atual

### 3. Sistema de Recursos
- **Localização**: `Source/RTSProject/RealTimeStrategy/Public/Economy/`
- **Relevância**: Coleta de recursos, armazenamento, economia
- **Uso**: Referência para sistema de recursos estilo Kenshi

### 4. Sistema de Construção
- **Localização**: `Source/RTSProject/RealTimeStrategy/Public/Construction/`
- **Relevância**: Construção de edifícios, placement, validação
- **Uso**: Implementar sistema de construção

### 5. Sistema de Facções
- **Localização**: `Source/RTSProject/RealTimeStrategy/Public/Game/`
- **Relevância**: Relações entre facções, diplomacia
- **Uso**: Expandir sistema de facções atual

### 6. Sistema de Câmera RTS
- **Localização**: `Source/RTSProject/RealTimeStrategy/Public/Player/`
- **Relevância**: Câmera RTS, bounds, zoom, pan
- **Uso**: Melhorar câmera atual

## Como Usar Durante o Desenvolvimento

### Exemplo de Prompt:
```
"Consulte o repositório ue4-rts e implemente um sistema de 
seleção de múltiplas unidades com box selection, similar ao 
que existe lá, mas adaptado para nosso sistema atual."
```

### Exemplo de Consulta Específica:
```
"Como o ue4-rts implementa o sistema de fila de comandos? 
Quero melhorar nosso RTSAIController com algo similar."
```

## Notas Importantes

⚠️ **Adaptação Necessária:**
- O ue4-rts é um plugin para UE4/UE5
- Nosso projeto é um módulo de jogo
- Adapte os padrões conforme necessário
- Não copie código diretamente, use como referência

✅ **Foque em:**
- Padrões de arquitetura
- Estrutura de classes
- Fluxo de dados
- Melhores práticas

## Recursos Adicionais

- [Documentação do ue4-rts](https://github.com/npruehs/ue4-rts/tree/develop/Documents/Manual)
- [Issues e Discussões](https://github.com/npruehs/ue4-rts/issues)
- [Pull Requests](https://github.com/npruehs/ue4-rts/pulls)

