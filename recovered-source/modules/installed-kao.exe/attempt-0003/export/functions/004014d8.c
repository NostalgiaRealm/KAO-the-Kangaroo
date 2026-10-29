/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014d8 thunk_FUN_0044d190
 * Signature and identifiers may be inferred. Body: 004014d8-004014dc
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044d190(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  char acStack_2000 [8188];
  undefined4 uStack_4;
  
  uStack_4 = 0x44d19a;
  if (param_4 == 0) {
    pcVar5 = s__>__s__i____s_s_004d3404;
  }
  else {
    pcVar5 = s__>__s__i___assertion_failed____s_004d341c;
  }
  FUN_004b364e(acStack_2000,pcVar5,param_2,param_3,param_1,&DAT_0055855c);
  uVar2 = 0xffffffff;
  pcVar5 = acStack_2000;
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
  pcVar5 = acStack_2000;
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

