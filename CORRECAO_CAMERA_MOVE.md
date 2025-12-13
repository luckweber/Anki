# 🔧 Correção: IA_CameraMove só se move para direita

## 🐛 Problema

O `IA_CameraMove` está se movendo apenas para a direita, não responde a W, S, A corretamente.

## 🔍 Causa

O problema está na configuração do **Swizzle Input Axis Values** no Enhanced Input.

O código espera:
- `MovementInput.X` = Forward/Backward (W = +1, S = -1)
- `MovementInput.Y` = Left/Right (A = -1, D = +1)

## ✅ Solução

### Opção 1: Remover Swizzle (RECOMENDADO - Mais Simples)

**Para cada tecla (W, S, A, D):**

1. Abra `IA_CameraMove` no Editor
2. Para cada mapeamento (W, S, A, D):
   - Expanda **Modifiers**
   - **Remova** o modificador "Swizzle Input Axis Values" (clique no ícone de lixeira)
   - **Adicione** um novo modificador: **"Negate"** ou configure o valor diretamente

**Configuração Correta (SEM Swizzle):**

| Tecla | Key | Modifiers | Output Esperado |
|-------|-----|-----------|-----------------|
| **W** | `W` | **Nenhum** (ou "Negate" se necessário) | `(1, 0)` → Forward |
| **S** | `S` | **Negate** (para inverter X) | `(-1, 0)` → Backward |
| **A** | `A` | **Nenhum** (ou configurar Y) | `(0, -1)` → Left |
| **D** | `D` | **Nenhum** (ou configurar Y) | `(0, 1)` → Right |

### Opção 2: Usar Swizzle Correto

Se quiser manter o Swizzle, use **"XYZ"** (sem trocar eixos) ou configure manualmente:

| Tecla | Key | Swizzle | Output Esperado |
|-------|-----|---------|-----------------|
| **W** | `W` | **XYZ** (ou nenhum) | `(1, 0)` → Forward |
| **S** | `S` | **XYZ** + **Negate X** | `(-1, 0)` → Backward |
| **A** | `A` | **XYZ** (ou configurar Y) | `(0, -1)` → Left |
| **D** | `D` | **XYZ** (ou configurar Y) | `(0, 1)` → Right |

## 🎯 Configuração Passo a Passo (Opção 1 - Recomendada)

### 1. Abra `IA_CameraMove` no Editor

### 2. Para a tecla W:
- Key: `W`
- **Remova** qualquer modificador "Swizzle Input Axis Values"
- **Adicione** modificador (se necessário): **"Input Modifier Swizzle Axis"** → Deixe como **"XYZ"** (padrão)
- Ou simplesmente **não use modificadores** e configure o valor diretamente

### 3. Para a tecla S:
- Key: `S`
- **Remova** qualquer modificador "Swizzle Input Axis Values"
- **Adicione** modificador: **"Input Modifier Negate"** → Negate **X Axis**
- Output deve ser: `(-1, 0)`

### 4. Para a tecla A:
- Key: `A`
- **Remova** qualquer modificador "Swizzle Input Axis Values"
- Configure para output: `(0, -1)` (Left)
- Pode precisar de **"Input Modifier Swizzle Axis"** → **"ZYX"** ou configurar manualmente

### 5. Para a tecla D:
- Key: `D`
- **Remova** qualquer modificador "Swizzle Input Axis Values"
- Configure para output: `(0, 1)` (Right)
- Pode precisar de **"Input Modifier Swizzle Axis"** → **"ZYX"** ou configurar manualmente

## 🔧 Alternativa: Usar Keyboard WASD Diretamente

A forma mais simples é usar o **Keyboard WASD** diretamente sem Swizzle:

1. **W** → Key: `W` → Output: `(1, 0)` (Forward)
2. **S** → Key: `S` → Output: `(-1, 0)` (Backward) - Use **Negate X**
3. **A** → Key: `A` → Output: `(0, -1)` (Left) - Use **Swizzle ZYX** ou configure Y
4. **D** → Key: `D` → Output: `(0, 1)` (Right) - Use **Swizzle ZYX** ou configure Y

## 📝 Verificação

Após configurar, teste:
- **W** → Câmera move para frente
- **S** → Câmera move para trás
- **A** → Câmera move para esquerda
- **D** → Câmera move para direita

## 💡 Dica

O problema comum é que o **Swizzle YXZ** troca os eixos X e Y, fazendo com que:
- W (que deveria ser Forward no X) vira algo no Y
- D (que deveria ser Right no Y) vira algo no X

**Solução**: Remova o Swizzle YXZ ou use XYZ (sem trocar eixos).

