# ⚡ Solução Rápida: Efeitos do Player

## 🎯 Solução Mais Simples

O `UGE_InitializeAttributes` já existe em C++! Você só precisa **atribuí-lo ao personagem**.

---

## 📝 Passo a Passo (2 minutos)

### 1. No `BP_RTSPlayerCharacter`:

1. **Abra** `BP_RTSPlayerCharacter`
2. **Class Defaults** → Procure a seção **RTS** → **Abilities**
3. **Default Effects**: Clique no **+** para adicionar
4. **Selecione**: `GE_InitializeAttributes` (procure na lista)
5. **Compile** e **Save**

### 2. (Opcional) Adicionar Regeneração de Stamina:

1. **Default Effects**: Clique no **+** novamente
2. **Selecione**: `GE_StaminaRegen` (para regeneração passiva)
3. **Compile** e **Save**

---

## 🧪 Teste

1. **Compile** o projeto
2. **Play** o jogo
3. **Selecione** um personagem
4. Pressione **'** (apostrophe) para abrir debug GAS
5. **Verifique**:
   - ✅ **Gameplay Effects** deve mostrar `GE_InitializeAttributes`
   - ✅ **Attributes** devem ter valores corretos:
     - Health: 100 (não mais 0)
     - MaxHealth: 100
     - Stamina: 100
     - MaxStamina: 100
     - MeleeDamage: 10
     - Defense: 0
     - AttackSpeed: 1.0

---

## 📊 O que o GE_InitializeAttributes faz

O efeito em C++ já configura:
- ✅ Health = 100
- ✅ MaxHealth = 100
- ✅ Stamina = 100
- ✅ MaxStamina = 100
- ✅ MeleeDamage = 10
- ✅ Defense = 0
- ✅ AttackSpeed = 1.0

**Nota:** Os atributos de stats (Strength, Toughness, etc.) começam com valor padrão do AttributeSet (1.0). Se quiser valores diferentes, você pode:
1. Criar um Blueprint filho de `GE_InitializeAttributes`
2. Adicionar modifiers para Strength, Toughness, etc.

---

## 🐛 Se não funcionar

### Verificar se está no Servidor:

Os efeitos só aplicam no servidor. Verifique:
- Está jogando em **Standalone** ou **Listen Server**?
- Se estiver em **Client**, os efeitos não aparecerão até serem replicados

### Verificar Possession:

Os efeitos são aplicados em `PossessedBy()`. Verifique:
- O personagem tem um **AIController** atribuído?
- **Auto Possess AI** = `Placed in World or Spawned`?

### Adicionar Logs:

O código agora tem logs. Verifique **Output Log**:
- Deve aparecer: `"ApplyDefaultEffects: Applying X effects"`
- Se aparecer `"No authority"` → Está rodando como Client

---

## ✅ Pronto!

Depois de adicionar `GE_InitializeAttributes` aos **Default Effects**, os atributos devem ser inicializados corretamente!

