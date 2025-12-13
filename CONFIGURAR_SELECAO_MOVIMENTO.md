# 🎮 Configuração: Seleção e Movimento de Unidades (Kenshi-style)

Guia completo para configurar seleção de unidades e comandos de movimento (click para mover).

---

## 📋 Pré-requisitos

- ✅ Câmera configurada e funcionando (WASD)
- ✅ Projeto compilado
- ✅ Enhanced Input habilitado no projeto

---

## 📝 Passo 1: Criar Input Actions

### 1.1 IA_Select (Digital/bool)

**Content Browser** → **Add** → **Input** → **Input Action**

- **Nome**: `IA_Select`
- **Value Type**: `Digital` (bool)
- **Salvar em**: `Content/Input/IA_Select`

**Configuração:**
- Deixe como está (não precisa de modificadores)

### 1.2 IA_Command (Digital/bool)

**Content Browser** → **Add** → **Input** → **Input Action**

- **Nome**: `IA_Command`
- **Value Type**: `Digital` (bool)
- **Salvar em**: `Content/Input/IA_Command`

**Configuração:**
- Deixe como está (não precisa de modificadores)

---

## 📝 Passo 2: Criar Input Mapping Context

### 2.1 IMC_Default

**Content Browser** → **Add** → **Input** → **Input Mapping Context**

- **Nome**: `IMC_Default`
- **Salvar em**: `Content/Input/IMC_Default`

### 2.2 Configurar Mappings

Abra `IMC_Default` e adicione os mapeamentos:

#### IA_Select (Digital)
1. **Action**: `IA_Select`
2. **Mappings**:
   - **Key**: `Left Mouse Button`
   - **Triggers**: Nenhum
   - **Modifiers**: Nenhum

#### IA_Command (Digital)
1. **Action**: `IA_Command`
2. **Mappings**:
   - **Key**: `Right Mouse Button`
   - **Triggers**: Nenhum
   - **Modifiers**: Nenhum

---

## 📝 Passo 3: Criar Blueprint do PlayerController

### 3.1 BP_RTSPlayerController

**Content Browser** → **Add** → **Blueprint Class**

- **Parent Class**: `RTSPlayerController` (procure na lista)
- **Nome**: `BP_RTSPlayerController`
- **Salvar em**: `Content/Blueprints/BP_RTSPlayerController`

### 3.2 Configurar BP_RTSPlayerController

Abra `BP_RTSPlayerController` e no **Details Panel**, configure:

| Propriedade | Valor |
|-------------|-------|
| **Default Mapping Context** | `IMC_Default` |
| **Select Action** | `IA_Select` |
| **Command Action** | `IA_Command` |
| **Click FX** | (Opcional - pode deixar None por enquanto) |

---

## 📝 Passo 4: Configurar GameMode

### 4.1 BP_RTSGameMode

**Content Browser** → **Add** → **Blueprint Class**

- **Parent Class**: `RTSGameMode` (procure na lista)
- **Nome**: `BP_RTSGameMode`
- **Salvar em**: `Content/Blueprints/BP_RTSGameMode`

### 4.2 Configurar BP_RTSGameMode

Abra `BP_RTSGameMode` e no **Details Panel**, configure:

| Propriedade | Valor |
|-------------|-------|
| **Player Controller Class** | `BP_RTSPlayerController` |
| **HUD Class** | `RTSHUD` (ou `BP_RTSHUD` se criou um) |
| **Default Pawn Class** | `RTSCameraManager` (ou `BP_RTSCameraManager`) |

---

## 📝 Passo 5: Criar Personagem de Teste

### 5.1 BP_RTSPlayerCharacter

**Content Browser** → **Add** → **Blueprint Class**

- **Parent Class**: `RTSPlayerCharacter` (procure na lista)
- **Nome**: `BP_RTSPlayerCharacter`
- **Salvar em**: `Content/Blueprints/Characters/BP_RTSPlayerCharacter`

### 5.2 Configurar BP_RTSPlayerCharacter

Abra `BP_RTSPlayerCharacter` e configure:

1. **Components**:
   - Adicione uma **Mesh** (Skeletal Mesh ou Static Mesh)
   - Configure **Capsule Component** (tamanho adequado)

2. **Details Panel**:
   - **Is Player Controllable**: ✅ `true` (já deve estar)
   - **Use Player State ASC**: ✅ `true` (já deve estar)

3. **AI Controller Class**:
   - **AIController Class**: `RTSAIController` (ou `BP_RTSAIController`)

### 5.3 Configurar AIController

**Content Browser** → **Add** → **Blueprint Class**

- **Parent Class**: `RTSAIController` (procure na lista)
- **Nome**: `BP_RTSAIController`
- **Salvar em**: `Content/Blueprints/AI/BP_RTSAIController`

**Configuração:**
- Deixe como está por enquanto (já tem pathfinding básico)

---

## 📝 Passo 6: Configurar o Mapa

### 6.1 Abrir o Mapa

Abra seu mapa principal (ou crie um novo).

### 6.2 Configurar World Settings

**Window** → **World Settings**

No painel **World Settings**, configure:

| Propriedade | Valor |
|-------------|-------|
| **Game Mode Override** | `BP_RTSGameMode` |

### 6.3 Adicionar Personagem de Teste

1. No **Content Browser**, arraste `BP_RTSPlayerCharacter` para o mundo
2. Posicione em um local visível
3. **IMPORTANTE**: O personagem precisa ter um **AIController** atribuído

**Para garantir que o AIController está configurado:**
- Selecione o personagem no mundo
- No **Details Panel**, em **Pawn**:
  - **Auto Possess AI**: `Placed in World or Spawned`
  - **AIController Class**: `BP_RTSAIController`

---

## 📝 Passo 7: Configurar Navigation Mesh (NavMesh)

### 7.1 Criar NavMesh Bounds Volume

**IMPORTANTE**: Para os personagens se moverem, você precisa de um **Navigation Mesh** (NavMesh).

1. No **Place Actors** (ou **Modes**), procure por **NavMesh Bounds Volume**
2. Arraste para o mundo
3. **Scale** o volume para cobrir toda a área onde os personagens podem se mover
4. **Build** o NavMesh:
   - **Window** → **World Settings**
   - Ou pressione **P** (visualização do NavMesh - deve aparecer verde)

**Nota**: O NavMesh é necessário para o `SimpleMoveToLocation` funcionar (pathfinding).

---

## 📝 Passo 8: Configurar Collision para Raycast

### 8.1 Verificar Collision Channels

O sistema de seleção usa raycast (`GetHitResultAtCursor`). Certifique-se de que:

1. **Personagens** têm **Collision Enabled**:
   - **Collision Preset**: `Pawn` ou `Character`
   - **Collision Enabled**: `Query and Physics` ou `Query Only`

2. **Chão/Terreno** tem **Collision Enabled**:
   - Para comandos de movimento funcionarem, o chão precisa ter collision

### 8.2 Configurar Collision no Personagem

No `BP_RTSPlayerCharacter`:
- **Capsule Component** → **Collision**:
  - **Collision Preset**: `Pawn`
  - **Object Type**: `Pawn`
  - **Collision Enabled**: `Query and Physics`

---

## 🧪 Passo 9: Testar

### 9.1 Compilar e Play

1. **Compile** o projeto
2. **Play** (PIE ou Standalone)

### 9.2 Testar Seleção

1. **Left Click** em um personagem → Deve selecionar
2. **Left Click** em outro personagem → Deve trocar seleção
3. **Left Shift + Left Click** em outro personagem → Deve adicionar à seleção
4. **Left Click** no chão (sem personagem) → Deve limpar seleção

### 9.3 Testar Movimento

1. **Selecione** um personagem (Left Click)
2. **Right Click** no chão → Personagem deve se mover para o local
3. **Right Click** em outro personagem → Deve atacar (se for inimigo) ou mover (se for aliado)

---

## 🐛 Troubleshooting

### Problema: Personagem não seleciona

**Soluções:**
1. Verifique se `IA_Select` está configurado no `BP_RTSPlayerController`
2. Verifique se `IMC_Default` está configurado no `BP_RTSPlayerController`
3. Verifique se o personagem tem **Collision Enabled**
4. Verifique se o personagem é do tipo `RTSPlayerCharacter` ou `RTSCharacterBase`
5. Verifique se `SelectionComponent` está habilitado no personagem

### Problema: Personagem não se move

**Soluções:**
1. Verifique se `IA_Command` está configurado no `BP_RTSPlayerController`
2. Verifique se o personagem tem um **AIController** atribuído
3. Verifique se o **AIController Class** está configurado no personagem
4. Verifique se o chão tem **Collision Enabled** (para raycast funcionar)
5. **VERIFIQUE SE TEM NAVMESH** - Pressione **P** para visualizar (deve aparecer verde)
6. Se não tiver NavMesh, adicione um **NavMesh Bounds Volume** e cubra a área
7. Verifique os logs: `LogRTSController` deve mostrar "Move command to: ..."

### Problema: Personagem não aparece no mundo

**Soluções:**
1. Verifique se o personagem tem uma **Mesh** configurada
2. Verifique se o personagem está dentro dos limites do mundo
3. Verifique se não há erros de compilação

### Problema: Câmera não funciona

**Soluções:**
1. Verifique se `BP_RTSGameMode` tem **Default Pawn Class** = `RTSCameraManager` (ou `BP_RTSCameraManager`)
2. Verifique se a câmera está configurada corretamente (veja `CONFIGURAR_INPUT_CAMERA.md`)

---

## 📊 Checklist Final

Antes de testar, verifique:

- [ ] `IA_Select` criado e configurado
- [ ] `IA_Command` criado e configurado
- [ ] `IMC_Default` criado com ambos os mapeamentos
- [ ] `BP_RTSPlayerController` criado e configurado
- [ ] `BP_RTSGameMode` criado e configurado
- [ ] `BP_RTSPlayerCharacter` criado com Mesh e Collision
- [ ] `BP_RTSAIController` criado
- [ ] **NavMesh Bounds Volume** adicionado ao mundo e cobrindo a área
- [ ] NavMesh construído (pressione P para visualizar - deve aparecer verde)
- [ ] Mapa configurado com `BP_RTSGameMode`
- [ ] Personagem de teste no mundo com AIController
- [ ] Collision configurado no personagem e chão
- [ ] Projeto compilado sem erros

---

## 🎯 Próximos Passos

Após configurar e testar:

1. **Box Selection**: Implementar seleção em área (arrastar mouse)
2. **Visual Feedback**: Adicionar indicadores visuais de seleção
3. **Formações**: Implementar formações para múltiplas unidades
4. **Control Groups**: Implementar grupos de controle (Ctrl+1-9)

---

## 📚 Referências

- `CONFIGURAR_INPUT_CAMERA.md` - Configuração da câmera
- `.cursorrules` - Documentação completa do projeto
- `RTSPlayerController.h/cpp` - Código fonte do PlayerController

