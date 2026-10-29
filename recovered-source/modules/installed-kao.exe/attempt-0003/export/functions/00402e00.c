/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e00 thunk_FUN_004066f0
 * Signature and identifiers may be inferred. Body: 00402e00-00402e04
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_004066f0(char *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  undefined4 *puVar8;
  undefined1 auStack_8 [4];
  int iStack_4;
  
  if (DAT_005ccf78 == 0) {
    return 1;
  }
  iVar2 = __strcmpi(param_1,(char *)&DAT_004e4894);
  if (iVar2 == 0) {
    return 1;
  }
  uVar4 = 0xffffffff;
  pcVar6 = param_1;
  do {
    pcVar7 = pcVar6;
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pcVar7 = pcVar6 + 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar7;
  } while (cVar1 != '\0');
  uVar4 = ~uVar4;
  pcVar6 = pcVar7 + -uVar4;
  pcVar7 = (char *)&DAT_004e4894;
  for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  puVar8 = &DAT_0050bda0;
  for (iVar2 = 10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  uVar3 = thunk_FUN_0049ac00(param_1,1,0x70,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
  thunk_FUN_0049a830(auStack_8,8,uVar3,0x71,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
  if (DAT_004e4870 != 0) {
    thunk_FUN_0049a740(DAT_004e4870,0x74,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
  }
  DAT_004e4870 = thunk_FUN_0049a380(iStack_4,0x75,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
  _DAT_0050bdac = iStack_4 * 2;
  _DAT_0050bdc0 = _DAT_0050bdac;
  thunk_FUN_0049a830(DAT_004e4870,iStack_4,uVar3,0x7a,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
  if (DAT_005ccf7c == 2) {
    if (DAT_004e488c != 0) {
      thunk_FUN_0049a740(DAT_004e488c,0x7d,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
    }
    DAT_004e488c = thunk_FUN_0049a380(iStack_4,0x7e,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
    thunk_FUN_0049a830(DAT_004e488c,iStack_4,uVar3,0x7f,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588)
    ;
  }
  thunk_FUN_0049aa80(uVar3,0x82,s_C__Tate_Tatuator_denis_jsrc_adpc_004cd588);
  return 1;
}

