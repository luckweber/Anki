# 🎬 Configurar Animation Blueprint no Personagem

## ✅ Animation Blueprint Criado

Você já criou o `ABP_Manny` (ou similar). Agora precisa atribuí-lo ao personagem.

---

## 📝 Passo 1: Atribuir Animation Blueprint ao Personagem

### No `BP_RTSPlayerCharacter`:

1. **Abra** `BP_RTSPlayerCharacter` no Editor
2. **Selecione** o **Mesh Component** (CharacterMesh0 ou similar)
3. No **Details Panel**, procure a seção **Animation**:
   - **Anim Class**: Selecione `ABP_Manny` (ou seu Animation Blueprint)
4. **Compile** e **Save**

---

## 📝 Passo 2: Verificar Variáveis do Animation Blueprint

O `ABP_Manny` usa **Ground Speed** para controlar a animação. Certifique-se de que:

1. **Event Graph** do Animation Blueprint:
   - Calcula `Ground Speed` baseado na velocidade do personagem
   - Conecta `Ground Speed` ao Blendspace `BS_MM_WalkRun`

2. **Variáveis necessárias:**
   - `Ground Speed` (float) - Velocidade atual do personagem
   - `Should Move` (bool) - Se está se movendo
   - `Is Falling` (bool) - Se está caindo

---

## 📝 Passo 3: Verificar Event Blueprint Update Animation

**No `ABP_Manny` → Event Graph:**

Certifique-se de que o `Event Blueprint Update Animation` está calculando `Ground Speed`:

```
Event Blueprint Update Animation
→ Get Character Movement
→ Get Velocity
→ Vector Length → Ground Speed
→ Ground Speed > 0 → Should Move
```

---

## 📝 Passo 4: Verificar Blendspace

**No `ABP_Manny` → AnimGraph:**

1. Verifique se o **Blendspace Player** (`BS_MM_WalkRun`) está configurado:
   - **Input**: `Ground Speed` (conectado)
   - **Output**: Conectado ao `Output Animation Pose`

2. O Blendspace deve ter:
   - **Idle** (Speed = 0)
   - **Walk** (Speed baixo)
   - **Run** (Speed alto)

---

## 🧪 Teste

1. **Compile** o projeto
2. **Play** o jogo
3. **Selecione** um personagem
4. **Right-click** no chão para mover
5. **Verifique**:
   - ✅ Personagem deve mostrar animação de **corrida** quando se move
   - ✅ Personagem deve mostrar animação de **idle** quando parado
   - ✅ Animação deve mudar suavemente entre idle e run

---

## 🐛 Troubleshooting

### Problema: Animação não aparece

**Soluções:**
1. Verifique se **Anim Class** está atribuído ao Mesh Component
2. Verifique se o **Skeleton** do Animation Blueprint corresponde ao Skeleton do Mesh
3. **Compile** o Animation Blueprint
4. **Compile** o Personagem Blueprint

### Problema: Animação sempre em idle

**Soluções:**
1. Verifique se `Ground Speed` está sendo calculado corretamente
2. Verifique se `Ground Speed` está conectado ao Blendspace
3. Verifique se o personagem está realmente se movendo (velocidade > 0)

### Problema: Animação muito rápida ou lenta

**Soluções:**
1. Ajuste a **Play Rate** do Blendspace
2. Ajuste a escala do `Ground Speed` no Event Graph
3. Verifique se a velocidade do personagem está correta (350 units/sec)

---

## 📊 Valores Esperados

**Ground Speed:**
- **Idle**: ~0
- **Walk**: ~100-200
- **Run**: ~300-400 (velocidade máxima = 350)

**Se o Ground Speed estiver muito alto (ex: 10413 como na imagem):**
- O cálculo pode estar errado
- Verifique se está usando `Vector Length` da velocidade
- A velocidade deve estar em units/sec, não em pixels ou outra unidade

---

## ✅ Checklist Final

Antes de testar:

- [ ] Animation Blueprint criado (`ABP_Manny` ou similar)
- [ ] **Anim Class** atribuído ao Mesh Component do personagem
- [ ] Skeleton do Animation Blueprint corresponde ao Skeleton do Mesh
- [ ] `Event Blueprint Update Animation` calcula `Ground Speed`
- [ ] `Ground Speed` está conectado ao Blendspace
- [ ] Blendspace tem animações de Idle, Walk, Run
- [ ] Animation Blueprint compilado
- [ ] Personagem Blueprint compilado
- [ ] Projeto compilado

---

## 🎯 Próximos Passos

Após configurar:

1. **Teste** a animação
2. Se funcionar, está tudo certo! ✅
3. Se não funcionar, verifique os logs e me diga o que aparece

A animação deve funcionar agora que o Animation Blueprint está criado e atribuído!

