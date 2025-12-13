# 🔧 Troubleshooting: Personagem não se move

## 🐛 Problema

O personagem é selecionado, mas não se move quando você faz right-click.

## 🔍 Análise dos Logs

**O que está funcionando:**
- ✅ Seleção funciona (left-click detecta personagem)
- ✅ FX aparece

**O que NÃO está funcionando:**
- ❌ **Nenhum log de `OnCommandPressed`** - O right-click não está sendo detectado!

## ✅ Verificações Necessárias

### 1. Verificar Input Action `IA_Command`

**No Editor:**
1. Abra `IA_Command`
2. Verifique:
   - **Value Type**: `Digital` (bool)
   - Está configurado corretamente

**No `IMC_Default`:**
1. Abra `IMC_Default`
2. Verifique se `IA_Command` está mapeado:
   - **Action**: `IA_Command`
   - **Key**: `Right Mouse Button`
   - **Triggers**: Nenhum
   - **Modifiers**: Nenhum

**No `BP_RTSPlayerController`:**
1. Abra `BP_RTSPlayerController`
2. Verifique **Class Defaults**:
   - **Command Action** = `IA_Command` ✅

### 2. Verificar se Right-Click está sendo capturado

**Teste simples:**
1. Play o jogo
2. **Selecione** um personagem (left-click)
3. **Right-click** no chão
4. Verifique **Output Log**:
   - Deve aparecer: `"=== OnCommandPressed CALLED ==="`
   - Se **NÃO aparecer**, o Input Action não está configurado corretamente

### 3. Verificar AIController

**O personagem precisa ter um AIController para se mover!**

**No `BP_RTSPlayerCharacter`:**
1. Abra o personagem no mundo (ou no Blueprint)
2. **Details Panel** → **Pawn**:
   - **Auto Possess AI**: `Placed in World or Spawned`
   - **AIController Class**: `BP_RTSAIController` (ou `RTSAIController`)

**Verificar se o Controller existe:**
1. No código, adicionei logs que mostram:
   - Se o unit tem Controller
   - Qual tipo de Controller
   - Se o movimento foi chamado

### 4. Verificar NavMesh

**O NavMesh é necessário para pathfinding!**

1. No Editor, pressione **P** para visualizar NavMesh
2. Deve aparecer uma área **verde** onde o personagem pode se mover
3. Se não aparecer:
   - Adicione **NavMesh Bounds Volume** ao mundo
   - Scale para cobrir a área
   - Build NavMesh

## 🔧 Soluções

### Solução 1: Verificar Input Action (Mais Provável)

**Se `OnCommandPressed` não está sendo chamado:**

1. **Verifique `IMC_Default`:**
   - Abra `IMC_Default`
   - Verifique se `IA_Command` está mapeado para `Right Mouse Button`
   - Se não estiver, adicione o mapeamento

2. **Verifique `BP_RTSPlayerController`:**
   - **Command Action** deve ser `IA_Command`
   - Se estiver NULL, configure

3. **Teste no Editor:**
   - Compile o projeto
   - Play
   - Right-click
   - Verifique logs

### Solução 2: Verificar AIController

**Se o personagem não tem Controller:**

1. **No Blueprint do personagem:**
   - **Event BeginPlay**
   - Adicione: **Spawn AI Controller** (se necessário)

2. **Ou configure no mundo:**
   - Selecione o personagem no mundo
   - **Details** → **Pawn** → **AIController Class** = `BP_RTSAIController`

### Solução 3: Verificar NavMesh

**Se o personagem tem Controller mas não se move:**

1. **Adicione NavMesh:**
   - **Place Actors** → **Volumes** → **NavMesh Bounds Volume**
   - Scale para cobrir a área
   - Build NavMesh (pressione P para visualizar)

2. **Verifique se o personagem está na área do NavMesh:**
   - O personagem precisa estar dentro da área verde do NavMesh

## 🧪 Teste Passo a Passo

### Teste 1: Right-Click está sendo detectado?

1. Play o jogo
2. **Selecione** um personagem (left-click)
3. **Right-click** no chão
4. **Verifique Output Log:**
   - ✅ Se aparecer `"=== OnCommandPressed CALLED ==="` → Input está OK
   - ❌ Se **NÃO aparecer** → Input Action não está configurado

### Teste 2: Comando está sendo enviado?

**Se o Teste 1 passou:**
1. Verifique logs:
   - Deve aparecer: `"Command issued to X selected units"`
   - Deve aparecer: `"=== CommandMoveToLocation CALLED ==="`

### Teste 3: Controller existe?

**Se o Teste 2 passou:**
1. Verifique logs:
   - Deve aparecer: `"Moving unit ... (Controller: ...)"`
   - ❌ Se aparecer `"Unit has no Controller!"` → Configure AIController

### Teste 4: NavMesh existe?

**Se o Teste 3 passou:**
1. Pressione **P** no Editor para visualizar NavMesh
2. Deve aparecer área verde
3. O personagem deve estar dentro da área verde

## 📊 Logs Esperados (Quando Funcionar)

**Right-click com unidade selecionada:**
```
LogRTSController: Warning: === OnCommandPressed CALLED ===
LogRTSController: Command issued to 1 selected units
LogRTSController: GetHitResultAtCursor: SUCCESS
LogRTSController: Hit Actor: StaticMeshActor_34 (Class: StaticMeshActor)
LogRTSController: Command: Move to location X=...
LogRTSController: Warning: === CommandMoveToLocation CALLED ===
LogRTSController: Selected Units Count: 1
LogRTSController: We are the server, executing move directly
LogRTSController: Moving unit ... to ... (Controller: BP_RTSAIController_C)
LogRTSController: Warning: === CommandMoveToLocation END ===
```

## 🎯 Próximos Passos

1. **Compile** o projeto com as novas correções
2. **Teste** right-click
3. **Verifique** os logs:
   - Se aparecer `OnCommandPressed` → Input está OK
   - Se aparecer `CommandMoveToLocation` → Comando está sendo enviado
   - Se aparecer `"Unit has no Controller"` → Configure AIController
   - Se não aparecer nada → Verifique Input Action

4. **Me envie os novos logs** após testar!

