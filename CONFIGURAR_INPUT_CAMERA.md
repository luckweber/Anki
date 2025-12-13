# 🎮 Configuração de Input da Câmera - Enhanced Input

## ✅ Checklist Rápido

1. ✅ Criar 5 Input Actions
2. ✅ Criar 1 Input Mapping Context
3. ✅ Criar Blueprint da Câmera
4. ✅ Configurar GameMode

---

## 📝 Passo 1: Criar Input Actions

### 1.1 IA_CameraMove (Vector2D)

**Content Browser** → **Add** → **Input** → **Input Action**

- **Nome**: `IA_CameraMove`
- **Value Type**: `Vector2D`
- **Salvar em**: `Content/Input/IA_CameraMove`

### 1.2 IA_CameraZoom (Axis1D)

- **Nome**: `IA_CameraZoom`
- **Value Type**: `Axis1D` (float)
- **Salvar em**: `Content/Input/IA_CameraZoom`

### 1.3 IA_CameraRotate (Digital/bool) - **SIMPLIFICADO!**

- **Nome**: `IA_CameraRotate`
- **Value Type**: `Digital` (bool) - **MUDANÇA**: Não precisa ser Axis1D!
- **Salvar em**: `Content/Input/IA_CameraRotate`
- **Nota**: O código agora calcula o delta do mouse automaticamente - muito mais simples!

### 1.4 IA_CameraFastMove (bool)

- **Nome**: `IA_CameraFastMove`
- **Value Type**: `Digital` (bool)
- **Salvar em**: `Content/Input/IA_CameraFastMove`

### 1.5 IA_CameraCtrlRotate (Digital/bool) - **SIMPLIFICADO!**

- **Nome**: `IA_CameraCtrlRotate`
- **Value Type**: `Digital` (bool) - **MUDANÇA**: Não precisa ser Axis1D!
- **Salvar em**: `Content/Input/IA_CameraCtrlRotate`
- **Nota**: O código agora calcula o delta do mouse automaticamente - muito mais simples!

---

## 📝 Passo 2: Criar Input Mapping Context

**Content Browser** → **Add** → **Input** → **Input Mapping Context**

- **Nome**: `IMC_Camera`
- **Salvar em**: `Content/Input/IMC_Camera`

### 2.1 Adicionar Mapeamentos

Clique em **+ Add** e configure:

#### IA_CameraMove (Vector2D) - **CONFIGURAÇÃO CORRIGIDA!**
1. **Action**: `IA_CameraMove`
2. **Tipo**: `Vector2D` (FVector2D)
3. **Mappings** (⚠️ **IMPORTANTE**: O código espera X=Forward/Backward, Y=Left/Right):

   **Configuração CORRETA (sem Swizzle YXZ):**
   
   | Tecla | Key | Modifiers | Output Esperado | Movimento |
   |-------|-----|-----------|-----------------|-----------|
   | **W** | `W` | **Nenhum** (ou XYZ) | `(1, 0)` | Forward (X+) |
   | **S** | `S` | **Negate X** | `(-1, 0)` | Backward (X-) |
   | **A** | `A` | **Swizzle ZYX** (ou configurar Y diretamente) | `(0, -1)` | Left (Y-) |
   | **D** | `D` | **Swizzle ZYX** (ou configurar Y diretamente) | `(0, 1)` | Right (Y+) |

   **⚠️ PROBLEMA COMUM:**
   - ❌ **ERRADO**: Swizzle `YXZ` → Troca X e Y, causando movimento apenas em uma direção
   - ✅ **CORRETO**: Sem Swizzle ou usar `XYZ` (padrão) para W/S, e `ZYX` ou configurar Y diretamente para A/D

   **Como o código processa:**
   ```cpp
   // MovementInput.X = Forward/Backward (W=+1, S=-1)
   // MovementInput.Y = Left/Right (A=-1, D=+1)
   FVector Movement = (Forward * MovementInput.X + Right * MovementInput.Y) * Speed;
   ```

   **Passo a Passo:**
   1. **W**: Key = `W`, Modifiers = **Nenhum** (ou "Input Modifier Swizzle Axis" → `XYZ`)
   2. **S**: Key = `S`, Modifiers = **"Input Modifier Negate"** → Negate **X Axis**
   3. **A**: Key = `A`, Modifiers = **"Input Modifier Swizzle Axis"** → `ZYX` (ou configurar para output Y = -1)
   4. **D**: Key = `D`, Modifiers = **"Input Modifier Swizzle Axis"** → `ZYX` (ou configurar para output Y = +1)

#### IA_CameraZoom (Axis1D)
1. **Action**: `IA_CameraZoom`
2. **Mappings**:
   - **Mouse Wheel** → **Key**: `Mouse Wheel Axis` → **Scale**: `1.0` (ou `-1.0` para inverter)

#### IA_CameraRotate (Digital/bool) - **Kenshi-style Drag Rotation**
1. **Action**: `IA_CameraRotate`
2. **Tipo**: `Digital` (bool) - **MUDANÇA**: Não precisa ser Axis1D!
3. **Mappings** (Configuração SIMPLES):

   **Configuração:**
   - **Key**: `Middle Mouse Button`
   - **Triggers**: Nenhum (deixar vazio)
   - **Modifiers**: Nenhum
   
   **Como funciona (Nova Abordagem):**
   - O código detecta quando Middle Mouse está **pressionado** (Started)
   - No **Tick**, calcula o **delta do mouse** manualmente (posição atual - posição anterior)
   - Rotaciona baseado no movimento do mouse em **pixels**
   - Quando solta o botão (Completed), para de rotacionar
   
   **Vantagens desta abordagem:**
   - ✅ Mais simples de configurar (só precisa do botão)
   - ✅ Funciona exatamente como Kenshi (segura e arrasta)
   - ✅ Não depende de configuração complexa do Enhanced Input
   - ✅ Rotação precisa baseada em pixels movidos
   - **NÃO** rotaciona automaticamente - só quando você arrasta

#### IA_CameraFastMove (bool)
1. **Action**: `IA_CameraFastMove`
2. **Mappings**:
   - **Left Shift** → **Key**: `Left Shift`

#### IA_CameraCtrlRotate (Digital/bool) - **Kenshi Alternative - SIMPLIFICADO!**
1. **Action**: `IA_CameraCtrlRotate`
2. **Tipo**: `Digital` (bool) - **MUDANÇA**: Não precisa ser Axis1D!
3. **Mappings** (MUITO SIMPLES):
   - **Key**: `Left Control`
   - **Triggers**: Nenhum
   - **Modifiers**: Nenhum
   
   **Funciona igual ao Middle Mouse:**
   - Segura **Ctrl**
   - Arrasta o mouse **esquerda/direita**
   - Câmera rotaciona (alternativa ao middle mouse)
   - **NÃO** rotaciona automaticamente - só quando você arrasta
   - O código calcula o delta do mouse automaticamente no Tick

---

## 📝 Passo 3: Criar Blueprint da Câmera

**Content Browser** → **Add** → **Blueprint Class**

- **Parent Class**: `RTSCameraManager` (procure na lista)
- **Nome**: `BP_RTSCameraManager`
- **Salvar em**: `Content/Blueprints/BP_RTSCameraManager`

### 3.1 Configurar no Details Panel

Abra `BP_RTSCameraManager` e no **Details Panel**, configure:

| Propriedade | Valor |
|-------------|-------|
| **Camera Mapping Context** | `IMC_Camera` |
| **Move Action** | `IA_CameraMove` |
| **Zoom Action** | `IA_CameraZoom` |
| **Rotate Action** | `IA_CameraRotate` |
| **Fast Move Action** | `IA_CameraFastMove` |
| **Ctrl Rotate Action** | `IA_CameraCtrlRotate` |

**Salve** o Blueprint (Ctrl+S)

---

## 📝 Passo 4: Configurar GameMode

**Content Browser** → **Add** → **Blueprint Class**

- **Parent Class**: `RTSGameMode`
- **Nome**: `BP_RTSGameMode`
- **Salvar em**: `Content/Blueprints/BP_RTSGameMode`

### 4.1 Configurar Default Pawn

No **Details Panel**:
- **Default Pawn Class**: `BP_RTSCameraManager`

**Salve** o Blueprint

### 4.2 Configurar no World Settings

1. No Editor, vá em **Edit** → **World Settings** (ou **Window** → **World Settings**)
2. Em **Game Mode**:
   - **GameMode Override**: `BP_RTSGameMode`

**OU** configure no **Project Settings**:
1. **Edit** → **Project Settings**
2. **Maps & Modes**
3. **Default GameMode**: `BP_RTSGameMode`

---

## 🎮 Testar

1. **Compile** o projeto (se necessário)
2. **Play** (PIE ou Standalone)
3. Teste:
   - **W/A/S/D** → Câmera deve se mover
   - **Mouse Wheel** → Zoom in/out
   - **Middle Mouse + Drag** → Segura middle mouse e arrasta esquerda/direita para rotar (Kenshi-style)
   - **Ctrl + Drag** → Alternativa ao middle mouse
   - **Shift** → Movimento rápido

**⚠️ IMPORTANTE - Rotação:**
- No Kenshi, você **segura** o botão e **arrasta** o mouse
- A rotação é baseada no **movimento do mouse** (delta), não automática
- Se rotacionar sozinho, verifique se o Input Action está configurado corretamente

---

## ⚠️ Troubleshooting

### ❌ Câmera não se move com WASD

**Verificar:**
1. ✅ `BP_RTSCameraManager` tem `CameraMappingContext` configurado?
2. ✅ `IMC_Camera` tem os mapeamentos W/A/S/D?
3. ✅ `IA_CameraMove` é do tipo `Vector2D`?
4. ✅ GameMode está usando `BP_RTSCameraManager`?

**Solução:**
- Verifique se o Input Mapping Context está com **Priority** alta (1 ou mais)
- Verifique se não há outro Input Context bloqueando

### ❌ Input Actions não aparecem na lista

**Solução:**
- Certifique-se de que os Input Actions foram **salvos** (Ctrl+S)
- **Recompile** o projeto se necessário
- Verifique se estão na pasta `Content/Input/`

### ❌ Rotação não funciona ou rotaciona automaticamente

**Problema:** Rotação deve ser baseada em **drag** (arraste), não automática.

**Solução (Nova Abordagem):**
1. ✅ Verifique se `IA_CameraRotate` é do tipo **Digital** (bool), não Axis1D
2. ✅ Verifique se **Middle Mouse Button** está configurado como **Key** (não como Trigger)
3. ✅ O código agora calcula o delta do mouse **automaticamente** no Tick
4. ✅ Não precisa configurar Mouse X - o código faz isso internamente
5. ✅ Teste: Segure middle mouse e arraste - deve rotacionar apenas quando arrastar

**Configuração Correta (SIMPLIFICADA):**
- **Tipo**: `Digital` (bool)
- **Key**: `Middle Mouse Button`
- **Triggers**: Nenhum
- **Modifiers**: Nenhum

**Como funciona agora:**
- Quando você pressiona Middle Mouse → Código marca `bIsRotating = true`
- No Tick → Código calcula delta do mouse (posição atual - anterior)
- Aplica rotação baseada em pixels movidos
- Quando solta → Para de rotacionar

**Vantagem:** Muito mais simples de configurar! Só precisa do botão.

### ❌ Enhanced Input não funciona

**Verificar Project Settings:**
1. **Edit** → **Project Settings**
2. **Engine** → **Input**
3. **Default Player Input Class**: Deve ser `EnhancedPlayerInput` ou deixar vazio (padrão)

---

## 📋 Resumo dos Assets Necessários

```
Content/
├── Input/
│   ├── IA_CameraMove.uasset
│   ├── IA_CameraZoom.uasset
│   ├── IA_CameraRotate.uasset
│   ├── IA_CameraFastMove.uasset
│   ├── IA_CameraCtrlRotate.uasset
│   └── IMC_Camera.uasset
└── Blueprints/
    ├── BP_RTSCameraManager.uasset
    └── BP_RTSGameMode.uasset
```

---

## ✅ Pronto!

Depois de configurar tudo, a câmera deve funcionar igual ao Kenshi:
- **WASD** para mover
- **Mouse Wheel** para zoom
- **Middle Mouse** para rotar
- **Shift** para movimento rápido

