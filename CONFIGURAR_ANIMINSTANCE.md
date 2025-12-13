# 🎬 Configurar RTSAnimInstance (C++)

## ✅ AnimInstance Criado!

Foi criado um `AnimInstance` em C++ (`URTSAnimInstance`) que fornece todas as variáveis de animação necessárias para os personagens RTS.

---

## 📊 Variáveis Disponíveis

### **Movement (Movimento)**

| Variável | Tipo | Descrição |
|----------|------|-----------|
| `Speed` | `float` | Velocidade atual (units/sec) |
| `NormalizedSpeed` | `float` | Velocidade normalizada (0-1) baseada em MaxWalkSpeed |
| `bIsMoving` | `bool` | Personagem está se movendo? |
| `bIsFalling` | `bool` | Personagem está caindo? |
| `bIsOnGround` | `bool` | Personagem está no chão? |
| `Direction` | `float` | Direção do movimento relativa ao forward (-180 a 180 graus) |
| `MovementMode` | `EMovementMode` | Modo de movimento atual (Walking, Falling, etc.) |

### **State (Estado)**

| Variável | Tipo | Descrição |
|----------|------|-----------|
| `bIsDead` | `bool` | Personagem está morto? |
| `bIsKnockedOut` | `bool` | Personagem está inconsciente? |
| `bIsInCombat` | `bool` | Personagem está em combate? |
| `HealthPercent` | `float` | Percentual de vida (0-1) |
| `StaminaPercent` | `float` | Percentual de stamina (0-1) |
| `bIsSelected` | `bool` | Personagem está selecionado? |

---

## 🎯 Como Usar

### 1. **Criar Animation Blueprint**

**No Editor:**

1. **Content Browser** → **Add** → **Animation** → **Animation Blueprint**
2. **Target Skeleton**: Selecione o skeleton do seu personagem (ex: `SK_Mannequin`)
3. **Parent Class**: `RTSAnimInstance` (procure na lista)
4. **Nome**: `ABP_RTSCharacter`
5. **Salvar em**: `Content/Animation/ABP_RTSCharacter`

### 2. **Configurar Anim Graph**

**No Animation Blueprint criado:**

1. **Event Graph**:
   - As variáveis já estão disponíveis automaticamente!
   - Não precisa fazer nada, elas são atualizadas no `NativeUpdateAnimation`

2. **Anim Graph**:
   - Crie uma **State Machine** (ex: `Locomotion`)
   - **Estados**:
     - **Idle**: Quando `bIsMoving == false`
     - **Walk**: Quando `bIsMoving == true && NormalizedSpeed < 0.5`
     - **Run**: Quando `bIsMoving == true && NormalizedSpeed >= 0.5`

3. **Transitions**:
   - **Idle → Walk**: `bIsMoving == true && NormalizedSpeed < 0.5`
   - **Walk → Run**: `NormalizedSpeed >= 0.5`
   - **Run → Walk**: `NormalizedSpeed < 0.5`
   - **Walk → Idle**: `bIsMoving == false`
   - **Run → Idle**: `bIsMoving == false`

### 3. **Atribuir ao Personagem**

**No `BP_RTSPlayerCharacter`:**

1. **Mesh Component** → **Anim Class**: `ABP_RTSCharacter`
2. **Compile** e **Save**

---

## 🎨 Exemplo de State Machine

```
Locomotion State Machine
├── Idle State
│   └── Animation: Idle_Anim
│   └── Transitions:
│       ├── To Walk: bIsMoving && NormalizedSpeed < 0.5
│       └── To Run: bIsMoving && NormalizedSpeed >= 0.5
│
├── Walk State
│   └── Animation: Walk_Anim (Speed: NormalizedSpeed)
│   └── Transitions:
│       ├── To Idle: !bIsMoving
│       └── To Run: NormalizedSpeed >= 0.5
│
└── Run State
    └── Animation: Run_Anim (Speed: NormalizedSpeed)
    └── Transitions:
        ├── To Idle: !bIsMoving
        └── To Walk: NormalizedSpeed < 0.5
```

---

## 🔧 Vantagens do C++ AnimInstance

### ✅ **Performance**
- Cálculos feitos em C++ (mais rápido que Blueprint)
- Atualização otimizada no `NativeUpdateAnimation`

### ✅ **Integração**
- Acesso direto aos componentes (BodyPart, Selection, AttributeSet)
- Sem necessidade de casting ou busca de componentes

### ✅ **Replicação**
- Variáveis podem ser replicadas facilmente (se necessário)
- Sincronização automática com o servidor

### ✅ **Manutenibilidade**
- Código centralizado e fácil de manter
- Fácil adicionar novas variáveis

### ✅ **Type Safety**
- Compile-time checking
- Menos erros em runtime

---

## 📝 Adicionar Novas Variáveis

**Se precisar adicionar novas variáveis:**

1. **No Header** (`RTSAnimInstance.h`):
   ```cpp
   UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Custom")
   bool bMyCustomVariable = false;
   ```

2. **No CPP** (`RTSAnimInstance.cpp`):
   ```cpp
   void URTSAnimInstance::UpdateStateVariables()
   {
       // ... código existente ...
       
       // Sua nova variável
       bMyCustomVariable = /* sua lógica */;
   }
   ```

3. **Compile** e use no Animation Blueprint!

---

## 🐛 Troubleshooting

### Problema: Variáveis não aparecem no Animation Blueprint

**Solução:**
1. Verifique se o **Parent Class** do Animation Blueprint é `RTSAnimInstance`
2. **Compile** o projeto C++
3. **Recompile** o Animation Blueprint

### Problema: Variáveis sempre em 0

**Solução:**
1. Verifique se o personagem tem os componentes necessários:
   - `BodyPartComponent`
   - `SelectionComponent`
   - `AttributeSet`
2. Verifique se o personagem está sendo atualizado (não está pausado)

### Problema: Animação não muda

**Solução:**
1. Verifique as **Transitions** no State Machine
2. Verifique se as condições estão corretas
3. Use **Debug** no Animation Blueprint para ver valores em tempo real

---

## ✅ Checklist

Antes de testar:

- [ ] `RTSAnimInstance` compilado
- [ ] Animation Blueprint criado com `RTSAnimInstance` como Parent Class
- [ ] State Machine configurada (Idle/Walk/Run)
- [ ] Transitions configuradas corretamente
- [ ] Animation Blueprint atribuído ao Mesh Component do personagem
- [ ] Projeto compilado

---

## 🎯 Próximos Passos

Após configurar:

1. **Compile** o projeto
2. **Teste** o personagem se movendo
3. **Verifique** se as animações mudam corretamente (Idle → Walk → Run)
4. **Ajuste** as transições se necessário

O `RTSAnimInstance` fornece todas as variáveis necessárias para animações RTS completas! 🎬

