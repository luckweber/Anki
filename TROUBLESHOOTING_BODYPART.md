# 🔧 Troubleshooting: RTSBodyPartComponent e Animação

## 🔍 Verificação: RTSBodyPartComponent

O `RTSBodyPartComponent` **NÃO deve interferir** com animação ou movimento normal, mas pode afetar se:

1. **Personagem está KO** (`bIsKnockedOut = true`)
2. **Personagem está morto** (`bIsDead = true`)
3. **GameplayEffects** (KOEffect, BleedingEffect) estão aplicados e afetam movimento

---

## ✅ Verificações

### 1. Verificar Estado do Personagem

**No Blueprint `BP_RTSPlayerCharacter`:**

1. **Event BeginPlay** → Adicione um **Print String**:
   ```
   Event BeginPlay
   → Get Body Part Component
   → Is Knocked Out → Print String: "KO: True/False"
   → Is Dead → Print String: "Dead: True/False"
   ```

2. **Play** e verifique:
   - Se `KO: True` → Personagem está inconsciente (não deve se mover)
   - Se `Dead: True` → Personagem está morto (não deve se mover)
   - Se ambos `False` → Estado normal, deve funcionar

### 2. Verificar GameplayEffects

**O componente pode aplicar:**
- `KOEffect` → Quando personagem está KO
- `BleedingEffect` → Quando está sangrando

**Verifique:**
1. No `BP_RTSPlayerCharacter` → **Body Part Component**:
   - **KO Effect**: Deve estar `None` ou configurado
   - **Bleeding Effect**: Deve estar `None` ou configurado

2. Se houver GameplayEffects aplicados:
   - Verifique se eles estão bloqueando movimento
   - Verifique se estão bloqueando animação

### 3. Verificar Movement Penalty

**O componente calcula `GetMovementPenalty()` mas não aplica automaticamente.**

**Se você estiver usando esse penalty:**
- Verifique onde está sendo aplicado
- Certifique-se de que não está zerando a velocidade

---

## 🐛 Problemas Comuns

### Problema 1: Personagem está KO

**Sintomas:**
- Personagem não se move
- Animação não funciona
- `bIsKnockedOut = true`

**Solução:**
- O personagem está inconsciente (comportamento esperado)
- Aguarde recuperação (30 segundos por padrão)
- Ou force recuperação no código/Blueprint

### Problema 2: Personagem está morto

**Sintomas:**
- Personagem não se move
- Animação não funciona
- `bIsDead = true`

**Solução:**
- O personagem está morto (comportamento esperado)
- Respawn ou cure o personagem

### Problema 3: GameplayEffect bloqueando movimento

**Sintomas:**
- Personagem não se move mesmo sem estar KO/morto
- GameplayEffect aplicado

**Solução:**
1. Verifique `KOEffect` e `BleedingEffect` no componente
2. Verifique se esses efeitos estão bloqueando movimento
3. Remova ou ajuste os efeitos temporariamente para testar

---

## 🧪 Teste Rápido

### Desabilitar BodyPartComponent Temporariamente

**Para testar se é o problema:**

1. No `BP_RTSPlayerCharacter`:
   - **Event BeginPlay**
   - **Get Body Part Component**
   - **Set Component Tick Enabled** → `false`

2. **Compile** e **Teste**:
   - Se animação funcionar → O componente pode estar interferindo
   - Se não funcionar → Problema é outro (Animation Blueprint, etc.)

### Verificar Estado Inicial

**No código, adicione logs temporários:**

```cpp
// Em RTSBodyPartComponent::BeginPlay
UE_LOG(LogTemp, Warning, TEXT("BodyPartComponent BeginPlay - KO: %s, Dead: %s"), 
    bIsKnockedOut ? TEXT("True") : TEXT("False"),
    bIsDead ? TEXT("True") : TEXT("False"));
```

---

## 📊 Análise do Código

**O que o componente faz:**
- ✅ Calcula `GetMovementPenalty()` (mas não aplica automaticamente)
- ✅ Aplica GameplayEffects (KOEffect, BleedingEffect)
- ✅ Processa bleeding, healing, KO recovery no Tick
- ❌ **NÃO desabilita movimento diretamente**
- ❌ **NÃO interfere com animação diretamente**

**O que pode afetar movimento:**
- GameplayEffects aplicados (KOEffect pode bloquear movimento)
- Estado KO ou Dead (comportamento esperado)

---

## ✅ Solução: Verificar Animation Blueprint

**O problema mais provável NÃO é o BodyPartComponent, mas sim:**

1. **Animation Blueprint não atribuído:**
   - No `BP_RTSPlayerCharacter` → **Mesh Component** → **Anim Class** = `ABP_Manny`

2. **Ground Speed calculado incorretamente:**
   - Na imagem, mostra `10413.905663` (muito alto!)
   - Deve ser ~0-400 (velocidade máxima = 350)
   - Verifique o cálculo no `ABP_Manny` → **Event Graph**

3. **Blendspace não configurado:**
   - Verifique se `BS_MM_WalkRun` está conectado corretamente

---

## 🎯 Próximos Passos

1. **Verifique** se Animation Blueprint está atribuído ao Mesh
2. **Verifique** o cálculo de Ground Speed (deve ser ~0-400, não 10000+)
3. **Teste** desabilitando BodyPartComponent temporariamente
4. **Verifique** se personagem está KO ou morto

**O BodyPartComponent provavelmente NÃO é o problema**, mas pode ser verificado facilmente desabilitando-o temporariamente.

