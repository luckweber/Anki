# 🔧 Troubleshooting: Click não está funcionando

## 🐛 Problema

O click (seleção e comandos) não está funcionando no jogo.

---

## ✅ Checklist de Verificação

### 1. Input Mode e Mouse Cursor

**Verificar no código:**
- ✅ `SetInputMode(InputMode)` está sendo chamado em `BeginPlay()`
- ✅ `SetShowMouseCursor(true)` está sendo chamado
- ✅ Input Mode é `FInputModeGameAndUI` (não `FInputModeGameOnly`)

**Se não funcionar, adicione no Blueprint:**
1. Abra `BP_RTSPlayerController`
2. No **Event BeginPlay**:
   - **Set Input Mode Game and UI**
   - **Set Show Mouse Cursor** → `true`

### 2. Input Actions Configurados

**Verificar:**
- ✅ `IA_Select` existe e está configurado como `Digital`
- ✅ `IA_Command` existe e está configurado como `Digital`
- ✅ `IMC_Default` tem ambos os mapeamentos:
  - `IA_Select` → `Left Mouse Button`
  - `IA_Command` → `Right Mouse Button`

**No Blueprint `BP_RTSPlayerController`:**
- ✅ **Default Mapping Context** = `IMC_Default`
- ✅ **Select Action** = `IA_Select`
- ✅ **Command Action** = `IA_Command`

### 3. Collision Channels

**O raycast precisa de Collision habilitado!**

**Verificar no personagem (`BP_RTSPlayerCharacter`):**
- **Capsule Component** → **Collision**:
  - **Collision Preset**: `Pawn` ou `Character`
  - **Collision Enabled**: `Query and Physics` ou `Query Only`
  - **Object Type**: `Pawn`

**Verificar no chão/terreno:**
- Precisa ter **Collision Enabled** para comandos de movimento funcionarem
- **Collision Preset**: `BlockAll` ou similar

### 4. Trace Channel para Raycast

**Verificar se o raycast está usando o channel correto:**

O código usa `GetHitResultAtCursor()` que por padrão usa `ECC_Visibility`.

**Para garantir que funciona:**
1. **Edit** → **Project Settings** → **Collision**
2. Verifique se **Visibility** channel está configurado
3. Ou modifique o código para usar um channel específico

### 5. PlayerController está sendo usado?

**Verificar:**
- ✅ `BP_RTSGameMode` → **Player Controller Class** = `BP_RTSPlayerController`
- ✅ O mapa está usando `BP_RTSGameMode` (World Settings)

### 6. Enhanced Input está habilitado?

**Verificar:**
- **Edit** → **Project Settings** → **Input**
- **Default Player Input Class**: Deve ser `EnhancedPlayerInput` ou similar
- **Enhanced Input** deve estar habilitado

---

## 🔧 Soluções

### Solução 1: Forçar Input Mode no Blueprint

Se o código não estiver funcionando, adicione no Blueprint:

1. Abra `BP_RTSPlayerController`
2. **Open Full Blueprint Editor** (se for data-only)
3. No **Event BeginPlay**:
   ```
   Event BeginPlay
   → Set Input Mode Game and UI
   → Set Show Mouse Cursor (true)
   ```

### Solução 2: Verificar Collision

**No personagem:**
1. Selecione `BP_RTSPlayerCharacter` no mundo
2. No **Details Panel**, verifique **Capsule Component**
3. **Collision** → **Collision Preset** = `Pawn`
4. **Collision Enabled** = `Query and Physics`

**Teste:**
- Pressione **G** no editor para ver collision
- O personagem deve ter uma cápsula verde/azul visível

### Solução 3: Adicionar Logs para Debug

**No código `RTSPlayerController.cpp`:**

Adicione logs temporários para verificar:

```cpp
void ARTSPlayerController::OnSelectPressed()
{
    UE_LOG(LogRTSController, Warning, TEXT("OnSelectPressed called!"));
    
    FHitResult HitResult;
    if (GetHitResultAtCursor(HitResult))
    {
        UE_LOG(LogRTSController, Warning, TEXT("Hit: %s"), *HitResult.GetActor()->GetName());
        // ... resto do código
    }
    else
    {
        UE_LOG(LogRTSController, Warning, TEXT("No hit result!"));
    }
}
```

**Verificar logs:**
- **Window** → **Output Log**
- Procure por `LogRTSController`
- Se não aparecer "OnSelectPressed called!", o Input Action não está sendo chamado
- Se aparecer "No hit result!", o problema é o raycast

### Solução 4: Verificar Trace Channel

**Modificar `GetHitResultAtCursor` para usar channel específico:**

No código, você pode modificar para usar um channel customizado:

```cpp
bool ARTSPlayerController::GetHitResultAtCursor(FHitResult& OutHit) const
{
    // Usar Visibility channel
    FCollisionQueryParams QueryParams;
    QueryParams.bTraceComplex = false;
    QueryParams.bReturnPhysicalMaterial = false;
    
    return GetHitResultUnderCursor(ECC_Visibility, QueryParams, OutHit);
}
```

### Solução 5: Verificar se Input está sendo capturado

**Teste simples:**
1. Adicione um **Print String** no Blueprint do PlayerController
2. No **Event BeginPlay**, adicione: `Print String: "PlayerController Started"`
3. Play e verifique se aparece na tela

**Se não aparecer:**
- O PlayerController não está sendo usado
- Verifique o GameMode

---

## 🧪 Teste Passo a Passo

### Teste 1: Mouse Cursor Visível?

1. Play o jogo
2. O cursor do mouse deve estar visível na tela
3. Se não estiver, adicione `Set Show Mouse Cursor` no Blueprint

### Teste 2: Input Action está sendo chamado?

1. Adicione logs (Solução 3)
2. Play e clique
3. Verifique **Output Log**
4. Se não aparecer log, o Input Action não está configurado

### Teste 3: Raycast está funcionando?

1. Adicione logs no `GetHitResultAtCursor`
2. Play e clique
3. Se aparecer "No hit result!", verifique Collision

### Teste 4: Personagem está sendo detectado?

1. Clique diretamente no personagem
2. Verifique logs
3. Se não detectar, verifique:
   - Collision do personagem
   - Tipo do personagem (deve ser `RTSCharacterBase` ou `RTSPlayerCharacter`)

---

## 🎯 Problemas Comuns

### Problema: Cursor não aparece

**Solução:**
- Adicione `Set Show Mouse Cursor` no Blueprint
- Verifique se Input Mode é `GameAndUI` (não `GameOnly`)

### Problema: Click não faz nada

**Solução:**
- Verifique se Input Actions estão configurados
- Verifique se `IMC_Default` está no PlayerController
- Adicione logs para verificar se está sendo chamado

### Problema: Click detecta, mas não seleciona

**Solução:**
- Verifique se o personagem é do tipo correto (`RTSCharacterBase`)
- Verifique se `SelectionComponent` está habilitado
- Verifique logs para ver o que está sendo detectado

### Problema: Raycast não detecta nada

**Solução:**
- Verifique Collision do personagem e chão
- Verifique Trace Channel
- Teste com `GetHitResultUnderCursor` diretamente

---

## 📝 Código de Debug Completo

Adicione isso temporariamente no `RTSPlayerController.cpp`:

```cpp
void ARTSPlayerController::OnSelectPressed()
{
    UE_LOG(LogRTSController, Warning, TEXT("=== OnSelectPressed START ==="));
    
    SelectPressTime = GetWorld()->GetTimeSeconds();
    GetMousePosition(SelectPressLocation.X, SelectPressLocation.Y);
    bIsSelectHeld = true;
    
    UE_LOG(LogRTSController, Warning, TEXT("Mouse Position: %f, %f"), SelectPressLocation.X, SelectPressLocation.Y);

    FHitResult HitResult;
    bool bHit = GetHitResultAtCursor(HitResult);
    
    UE_LOG(LogRTSController, Warning, TEXT("GetHitResultAtCursor: %s"), bHit ? TEXT("TRUE") : TEXT("FALSE"));
    
    if (bHit)
    {
        UE_LOG(LogRTSController, Warning, TEXT("Hit Actor: %s"), *GetNameSafe(HitResult.GetActor()));
        
        if (ARTSCharacterBase* ClickedUnit = Cast<ARTSCharacterBase>(HitResult.GetActor()))
        {
            UE_LOG(LogRTSController, Warning, TEXT("Clicked on RTSCharacterBase: %s"), *ClickedUnit->GetName());
            // ... resto do código
        }
        else
        {
            UE_LOG(LogRTSController, Warning, TEXT("Hit actor is not RTSCharacterBase"));
        }
    }
    else
    {
        UE_LOG(LogRTSController, Warning, TEXT("No hit result - check collision!"));
    }
    
    UE_LOG(LogRTSController, Warning, TEXT("=== OnSelectPressed END ==="));
}
```

**Execute e verifique os logs para identificar exatamente onde está falhando!**

---

## 🔍 Verificação Final

Antes de reportar o problema, verifique:

- [ ] Mouse cursor está visível na tela
- [ ] Input Actions estão configurados no PlayerController
- [ ] Input Mapping Context está configurado
- [ ] Collision está habilitado no personagem
- [ ] Personagem é do tipo `RTSCharacterBase` ou `RTSPlayerCharacter`
- [ ] Logs mostram que `OnSelectPressed` está sendo chamado
- [ ] Logs mostram que raycast está detectando algo

