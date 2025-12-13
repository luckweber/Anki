# Configuração de Input da Câmera (Kenshi-style) - Enhanced Input

> **NOTA**: Este guia assume que você está usando **Enhanced Input** do Unreal Engine 5.0+

## ✅ Passo 1: Criar Input Actions

No **Content Browser**, crie os seguintes **Input Actions**:

### 1.1 IA_CameraMove
- **Tipo**: `Value` → `Vector2D`
- **Path**: `Content/Input/IA_CameraMove`

### 1.2 IA_CameraZoom
- **Tipo**: `Value` → `Axis1D` (float)
- **Path**: `Content/Input/IA_CameraZoom`

### 1.3 IA_CameraRotate
- **Tipo**: `Value` → `Axis1D` (float)
- **Path**: `Content/Input/IA_CameraRotate`

### 1.4 IA_CameraFastMove
- **Tipo**: `Digital` → `bool`
- **Path**: `Content/Input/IA_CameraFastMove`

### 1.5 IA_CameraCtrlRotate
- **Tipo**: `Value` → `Axis1D` (float)
- **Path**: `Content/Input/IA_CameraCtrlRotate`

---

## ✅ Passo 2: Criar Input Mapping Context

Crie um **Input Mapping Context** chamado `IMC_Camera`:

**Path**: `Content/Input/IMC_Camera`

### 2.1 Mapear IA_CameraMove
- **Action**: `IA_CameraMove`
- **Mappings**:
  - `W` → `(0, 1)` (Forward)
  - `S` → `(0, -1)` (Backward)
  - `A` → `(-1, 0)` (Left)
  - `D` → `(1, 0)` (Right)
  - `Up Arrow` → `(0, 1)`
  - `Down Arrow` → `(0, -1)`
  - `Left Arrow` → `(-1, 0)`
  - `Right Arrow` → `(1, 0)`

### 2.2 Mapear IA_CameraZoom
- **Action**: `IA_CameraZoom`
- **Mappings**:
  - `Mouse Wheel Axis` → `1.0` (ou -1.0, dependendo da direção desejada)

### 2.3 Mapear IA_CameraRotate
- **Action**: `IA_CameraRotate`
- **Mappings**:
  - `Middle Mouse Button` → `Mouse XY` (ou `Mouse X` apenas para rotação horizontal)

### 2.4 Mapear IA_CameraFastMove
- **Action**: `IA_CameraFastMove`
- **Mappings**:
  - `Left Shift` → `true`

### 2.5 Mapear IA_CameraCtrlRotate
- **Action**: `IA_CameraCtrlRotate`
- **Mappings**:
  - `Left Control` + `Mouse X` → `Mouse X` (rotação alternativa)

---

## ✅ Passo 3: Configurar Blueprint da Câmera

1. Crie um **Blueprint** baseado em `RTSCameraManager`:
   - **Path**: `Content/Blueprints/BP_RTSCameraManager`

2. No **Details Panel**, configure:
   - **Camera Mapping Context**: `IMC_Camera`
   - **Move Action**: `IA_CameraMove`
   - **Zoom Action**: `IA_CameraZoom`
   - **Rotate Action**: `IA_CameraRotate`
   - **Fast Move Action**: `IA_CameraFastMove`
   - **Ctrl Rotate Action**: `IA_CameraCtrlRotate`

3. **Salve** o Blueprint

---

## ✅ Passo 4: Configurar GameMode

1. Crie um **Blueprint** baseado em `RTSGameMode`:
   - **Path**: `Content/Blueprints/BP_RTSGameMode`

2. No **Details Panel**, configure:
   - **Default Pawn Class**: `BP_RTSCameraManager` (ou `RTSCameraManager` se não usar Blueprint)

3. **Salve** o Blueprint

4. No **World Settings** (ou **Edit → Project Settings → Maps & Modes**):
   - **Default GameMode**: `BP_RTSGameMode`

---

## ✅ Passo 5: Verificar PlayerController

1. Crie um **Blueprint** baseado em `RTSPlayerController`:
   - **Path**: `Content/Blueprints/BP_RTSPlayerController`

2. No **Details Panel**, configure:
   - **Default Mapping Context**: (opcional, para comandos de seleção)

3. No **BP_RTSGameMode**, configure:
   - **Player Controller Class**: `BP_RTSPlayerController`

---

## 🎮 Controles Finais (Kenshi-style)

| Tecla | Ação |
|-------|------|
| **W/A/S/D** | Mover câmera |
| **Mouse Wheel** | Zoom in/out |
| **Middle Mouse Drag** | Rotar câmera |
| **Ctrl + Mouse Drag** | Rotar câmera (alternativa) |
| **Shift** | Movimento rápido |
| **Edge Scroll** | Mover quando mouse perto da borda |

---

## ⚠️ Troubleshooting

### Câmera não se move com WASD:
1. ✅ Verifique se `BP_RTSCameraManager` tem `CameraMappingContext` configurado
2. ✅ Verifique se `IMC_Camera` tem os mapeamentos corretos
3. ✅ Verifique se o GameMode está usando `BP_RTSCameraManager` como DefaultPawn
4. ✅ Verifique se o PlayerController está possuindo a câmera corretamente

### Input Actions não funcionam:
1. ✅ Verifique se os Input Actions estão com o tipo correto (Vector2D para Move, Axis1D para Zoom/Rotate)
2. ✅ Verifique se os mapeamentos estão corretos (W = Forward, etc.)
3. ✅ Verifique se o Enhanced Input está habilitado no Project Settings

### Câmera não aparece:
1. ✅ Verifique se o GameMode está configurado corretamente
2. ✅ Verifique se há um PlayerStart no nível
3. ✅ Verifique se a câmera está sendo spawnada na posição correta

---

## 📝 Notas Importantes

- **Enhanced Input** é obrigatório (UE 5.0+)
- O **Input Mapping Context** precisa ter **Priority** maior que outros contextos
- A câmera é um **Pawn**, não um Character
- No Kenshi, você controla a **câmera**, não os personagens diretamente com WASD

