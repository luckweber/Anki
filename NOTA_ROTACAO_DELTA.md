# 📝 Nota sobre Delta na Rotação da Câmera

## ❓ O que é "Delta"?

**Delta** = Diferença/Movimento relativo

No contexto de rotação da câmera:
- **Delta do Mouse** = Quantos **pixels** o mouse se moveu desde o último frame
- **NÃO** é baseado em tempo (DeltaTime)

## 🎮 Como funciona no Kenshi

1. Você **segura** o Middle Mouse Button
2. Você **arrasta** o mouse (move X pixels)
3. A câmera rotaciona baseada em **quantos pixels** você moveu
4. **NÃO** rotaciona automaticamente - só quando você arrasta

## ⚙️ No Enhanced Input

Quando você usa **Mouse X** como Key:
- O Enhanced Input **automaticamente** fornece o **delta** (movimento em pixels)
- Você **NÃO precisa** de modifiers especiais
- O valor retornado é: "quantos pixels o mouse se moveu horizontalmente"

## ❌ Erro Comum: "Scale By Delta Time"

**NÃO use "Scale By Delta Time"** para rotação drag-based porque:

1. **Multiplica pelo tempo** (DeltaTime)
2. **Depende do framerate**:
   - 60fps → Rotação mais rápida
   - 30fps → Rotação mais lenta
3. **Não é baseado no movimento do mouse** diretamente

## ✅ Configuração Correta

```
IA_CameraRotate:
├── Key: Mouse X
├── Triggers: Middle Mouse Button
└── Modifiers: None (NENHUM)
```

**Resultado:**
- Mouse X fornece: `-50` (moveu 50 pixels esquerda)
- Código: `TargetYaw += -50 * 0.5 = -25 graus`
- Rotação suave e consistente, independente do framerate

## 📊 Comparação

| Modifier | Resultado | Adequado? |
|----------|-----------|-----------|
| **None** | Movimento direto (pixels) | ✅ Sim - Kenshi-style |
| **Scale By Delta Time** | Multiplica pelo tempo | ❌ Não - depende de FPS |
| **Smooth** | Suaviza o movimento | ⚠️ Opcional - pode usar se quiser |

## 🎯 Resumo

**Delta = Movimento do Mouse em Pixels**

- O Enhanced Input já fornece isso automaticamente quando usa `Mouse X`
- **NÃO** precisa de modifiers
- **NÃO** use "Scale By Delta Time"
- Use "None" nos Modifiers

