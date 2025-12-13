# 🎯 Configurar Efeitos Iniciais do Personagem (GAS)

## 🐛 Problema

O personagem não tem efeitos aplicados (`Gameplay Effects [0]`) e os atributos estão com valores baixos (1, 0, 100).

## ✅ Solução: Criar e Configurar GameplayEffects

### Passo 1: Criar GameplayEffect de Inicialização

**No Editor:**

1. **Content Browser** → **Add** → **Blueprint Class**
2. **Parent Class**: `Gameplay Effect` (procure na lista)
3. **Nome**: `GE_InitializeAttributes` (ou use o C++ `UGE_InitializeAttributes` se já existir)
4. **Salvar em**: `Content/GameplayEffects/GE_InitializeAttributes`

### Passo 2: Configurar GE_InitializeAttributes

**Abra o GameplayEffect criado:**

1. **Duration Policy**: `Instant` (aplica valores iniciais uma vez)
2. **Period**: `Infinite` (não aplicável para Instant)

3. **Modifiers** (adicione para cada atributo):

   **Exemplo - Health:**
   - **Attribute**: `RTSAttributeSet.Health`
   - **Modifier Op**: `Override` (substitui valor)
   - **Magnitude Calculation Type**: `SetByCaller` ou `ScalableFloat`
   - **SetByCaller Data**: `Data.Health` (se usar SetByCaller)
   - **ScalableFloat**: `100.0` (valor inicial de Health)

   **Exemplo - MaxHealth:**
   - **Attribute**: `RTSAttributeSet.MaxHealth`
   - **Modifier Op**: `Override`
   - **Magnitude Calculation Type**: `ScalableFloat`
   - **ScalableFloat**: `100.0`

   **Exemplo - Strength:**
   - **Attribute**: `RTSAttributeSet.Strength`
   - **Modifier Op**: `Override`
   - **Magnitude Calculation Type**: `ScalableFloat`
   - **ScalableFloat**: `10.0` (valor inicial)

   **Repita para todos os atributos:**
   - Health, MaxHealth, Stamina, MaxStamina
   - Strength, Toughness, Dexterity, Athletics
   - MeleeAttack, MeleeDefense, Dodge
   - MeleeDamage, Defense, MovementSpeed, AttackSpeed

### Passo 3: Criar GameplayEffect de Regeneração (Opcional)

**Para regeneração passiva:**

1. **Content Browser** → **Add** → **Blueprint Class**
2. **Parent Class**: `Gameplay Effect`
3. **Nome**: `GE_StaminaRegen`
4. **Salvar em**: `Content/GameplayEffects/GE_StaminaRegen`

**Configuração:**
- **Duration Policy**: `Infinite` (efeito permanente)
- **Period**: `Has Period` → `0.1` (a cada 0.1 segundos)
- **Modifiers**:
  - **Attribute**: `RTSAttributeSet.Stamina`
  - **Modifier Op**: `Add` (adiciona valor)
  - **Magnitude Calculation Type**: `ScalableFloat`
  - **ScalableFloat**: `1.0` (regenera 1 ponto a cada 0.1s = 10/s)

### Passo 4: Atribuir ao Personagem

**No `BP_RTSPlayerCharacter`:**

1. **Class Defaults** → **RTS** → **Abilities**:
   - **Default Effects**: Clique no **+** para adicionar
   - Adicione: `GE_InitializeAttributes`
   - Adicione: `GE_StaminaRegen` (opcional, para regeneração)

2. **Compile** e **Save**

### Passo 5: Verificar Possession

**O efeito só é aplicado quando o personagem é "possessed" por um Controller.**

**Verifique:**
1. No mundo, o personagem deve ter um **AIController** atribuído
2. **Auto Possess AI**: `Placed in World or Spawned`
3. **AIController Class**: `BP_RTSAIController`

---

## 🧪 Teste

1. **Compile** o projeto
2. **Play** o jogo
3. **Selecione** um personagem
4. Pressione **'** (apostrophe) para abrir debug GAS
5. Verifique:
   - **Gameplay Effects** deve mostrar `GE_InitializeAttributes` (e `GE_StaminaRegen` se adicionado)
   - **Attributes** devem ter valores corretos (não mais 1, 0)

---

## 📊 Valores Iniciais Recomendados (Kenshi-style)

| Atributo | Valor Inicial | Descrição |
|----------|---------------|-----------|
| **Health** | 100 | HP inicial |
| **MaxHealth** | 100 | HP máximo (pode aumentar com Toughness) |
| **Stamina** | 100 | Stamina inicial |
| **MaxStamina** | 100 | Stamina máximo (pode aumentar com Athletics) |
| **Strength** | 10 | Força (0-100) |
| **Toughness** | 10 | Resistência (0-100) |
| **Dexterity** | 10 | Destreza (0-100) |
| **Athletics** | 10 | Atletismo (0-100) |
| **MeleeAttack** | 10 | Ataque corpo-a-corpo (0-100) |
| **MeleeDefense** | 10 | Defesa corpo-a-corpo (0-100) |
| **Dodge** | 10 | Esquiva (0-100) |
| **MeleeDamage** | 10 | Dano base |
| **Defense** | 0 | Defesa base |
| **MovementSpeed** | 1.0 | Multiplicador de velocidade (1.0 = normal) |
| **AttackSpeed** | 1.0 | Multiplicador de velocidade de ataque |

---

## 🔧 Alternativa: Usar C++ GameplayEffect

**Se você já tem `UGE_InitializeAttributes` em C++:**

1. **Content Browser** → **Add** → **Blueprint Class**
2. **Parent Class**: `GE_InitializeAttributes` (procure na lista)
3. **Nome**: `BP_GE_InitializeAttributes`
4. **Configure** os modifiers no Blueprint
5. **Atribua** ao personagem

---

## 🐛 Troubleshooting

### Problema: Efeitos não aparecem

**Soluções:**
1. Verifique se está no **servidor** (efeitos só aplicam no servidor)
2. Verifique se o personagem tem um **Controller** (AIController ou PlayerController)
3. Verifique se `PossessedBy()` está sendo chamado
4. Adicione logs no código para verificar

### Problema: Atributos ainda com valores baixos

**Soluções:**
1. Verifique se o GameplayEffect está configurado corretamente
2. Verifique se os **Modifiers** estão usando `Override` (não `Add` ou `Multiply`)
3. Verifique se os valores no **ScalableFloat** estão corretos
4. Verifique se o efeito está na lista **Default Effects**

### Problema: Efeito não persiste

**Soluções:**
1. Para valores iniciais, use **Duration Policy**: `Instant`
2. Para regeneração, use **Duration Policy**: `Infinite` com **Period**

---

## 📝 Exemplo Completo: GE_InitializeAttributes

**Configuração recomendada:**

```
Duration Policy: Instant
Modifiers:
  1. Health = 100 (Override)
  2. MaxHealth = 100 (Override)
  3. Stamina = 100 (Override)
  4. MaxStamina = 100 (Override)
  5. Strength = 10 (Override)
  6. Toughness = 10 (Override)
  7. Dexterity = 10 (Override)
  8. Athletics = 10 (Override)
  9. MeleeAttack = 10 (Override)
  10. MeleeDefense = 10 (Override)
  11. Dodge = 10 (Override)
  12. MeleeDamage = 10 (Override)
  13. Defense = 0 (Override)
  14. MovementSpeed = 1.0 (Override)
  15. AttackSpeed = 1.0 (Override)
```

---

## ✅ Checklist

Antes de testar:

- [ ] GameplayEffect `GE_InitializeAttributes` criado
- [ ] Modifiers configurados para todos os atributos
- [ ] Duration Policy = `Instant`
- [ ] Modifier Op = `Override`
- [ ] Valores configurados corretamente
- [ ] Efeito adicionado à lista **Default Effects** do personagem
- [ ] Personagem tem AIController atribuído
- [ ] Projeto compilado

---

## 🎯 Próximos Passos

Após configurar:

1. **Compile** e **Teste**
2. **Verifique** debug GAS (pressione **'**)
3. **Gameplay Effects** deve mostrar o efeito aplicado
4. **Attributes** devem ter valores corretos

Se ainda não funcionar, me envie os logs ou screenshots do debug GAS!

