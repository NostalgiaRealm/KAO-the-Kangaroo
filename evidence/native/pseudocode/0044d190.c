// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0044d190

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044d190(void)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  undefined4 in_stack_00002004;
  undefined4 in_stack_00002008;
  undefined4 in_stack_0000200c;
  int in_stack_00002010;
  char *pcVar5;
  
  FUN_004b3b20();
  if (in_stack_00002010 == 0) {
    pcVar5 = s__>__s__i____s_s_004d3404;
  }
  else {
    pcVar5 = s__>__s__i___assertion_failed____s_004d341c;
  }
  FUN_004b364e(&stack0x00000000,pcVar5,in_stack_00002008,in_stack_0000200c,in_stack_00002004,
               &DAT_0055855c);
  uVar2 = 0xffffffff;
  pcVar5 = (char *)register0x00000010;
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    cVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
  } while (cVar1 != '\0');
  if (0xfff < ~uVar2 - 1) {
    thunk_FUN_0042ec60(s_CallStackThrow____callstack_buff_004d33cc);
  }
  uVar2 = 0xffffffff;
  _DAT_0055955c = 1;
  pcVar5 = (char *)register0x00000010;
  do {
    pcVar4 = pcVar5;
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    pcVar4 = pcVar5 + 1;
    cVar1 = *pcVar5;
    pcVar5 = pcVar4;
  } while (cVar1 != '\0');
  uVar2 = ~uVar2;
  pcVar5 = pcVar4 + -uVar2;
  pcVar4 = (char *)&DAT_0055855c;
  for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined4 *)pcVar4 = *(undefined4 *)pcVar5;
    pcVar5 = pcVar5 + 4;
    pcVar4 = pcVar4 + 4;
  }
  for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *pcVar4 = *pcVar5;
    pcVar5 = pcVar5 + 1;
    pcVar4 = pcVar4 + 1;
  }
  return;
}


