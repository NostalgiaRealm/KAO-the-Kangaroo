/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030da thunk_FUN_0047a8c0
 * Signature and identifiers may be inferred. Body: 004030da-004030de
 * Decompiler message: 
 */

int thunk_FUN_0047a8c0(void)

{
  float fVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 in_stack_00000010;
  float in_stack_00000014;
  undefined4 in_stack_00000018;
  undefined4 in_stack_0000001c;
  float in_stack_00000020;
  undefined4 in_stack_00000024;
  undefined4 in_stack_00000038;
  undefined4 in_stack_00000054;
  float in_stack_00000058;
  undefined4 in_stack_0000005c;
  undefined4 in_stack_00000060;
  float in_stack_00000064;
  undefined4 in_stack_00000068;
  undefined4 auStack_90 [26];
  undefined1 *puStack_28;
  code *pcStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  char *pcStack_14;
  
  fVar1 = in_stack_00000014;
  iVar3 = 0;
  piVar2 = &DAT_0058d5c0;
  do {
    if (*piVar2 == 0) {
      (&DAT_0058d5c0)[iVar3 * 0x38] = 1;
      *(int *)(&DAT_0058d634 + iVar3 * 0xe0) = iVar3;
      if (DAT_005ab27c < iVar3) {
        DAT_005ab27c = iVar3;
      }
      *(short *)(iVar3 * 2 + 0x58ccd0) = (short)DAT_005a95b0;
      goto LAB_0047a8f1;
    }
    piVar2 = piVar2 + 0x38;
    iVar3 = iVar3 + 1;
  } while ((int)piVar2 < 0x5a95c0);
  pcStack_14 = s_Internal_Error__cannot_create_pa_004ddf24;
  uStack_18 = 0x47a8eb;
  thunk_FUN_0042ec60();
  iVar3 = -1;
LAB_0047a8f1:
  if (in_stack_00000020 < in_stack_00000014) {
    in_stack_00000014 = in_stack_00000020;
    in_stack_00000020 = fVar1;
  }
  in_stack_00000058 = in_stack_00000014;
  in_stack_00000054 = in_stack_00000010;
  in_stack_00000064 = in_stack_00000020;
  in_stack_0000005c = in_stack_00000018;
  in_stack_00000060 = in_stack_0000001c;
  in_stack_00000068 = in_stack_00000024;
  pcStack_14 = (char *)0x0;
  uStack_18 = 0;
  uStack_1c = 0;
  uStack_20 = in_stack_00000038;
  pcStack_24 = thunk_FUN_0047a390;
  puStack_28 = &LAB_00401cb7;
  puVar6 = auStack_90;
  puVar5 = (undefined4 *)register0x00000010;
  for (iVar4 = 0x1a; puVar5 = puVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar6 = *puVar5;
    puVar6 = puVar6 + 1;
  }
  thunk_FUN_004794d0(&DAT_0058d5a8 + iVar3 * 0x38,in_stack_00000038,in_stack_00000038);
  thunk_FUN_00496c30((&DAT_0058d610)[iVar3 * 0x38],&stack0x00000054,&stack0x00000060);
  return iVar3;
}

