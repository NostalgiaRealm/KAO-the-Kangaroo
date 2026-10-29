/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401811 thunk_FUN_004969b0
 * Signature and identifiers may be inferred. Body: 00401811-00401815
 * Decompiler message: 
 */

uint thunk_FUN_004969b0(int param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  
  uVar4 = 0;
  if (DAT_005c8bd8 != 0) {
    piVar1 = &DAT_005b4c24;
    do {
      if (*piVar1 != 0) break;
      uVar4 = uVar4 + 1;
      piVar1 = piVar1 + 0x14;
    } while (uVar4 < DAT_005c8bd8);
    if (0x3ff < (int)uVar4) {
      thunk_FUN_0042ec60(s_pg_Create____Too_many_prtgroups__004de95c);
    }
  }
  if (uVar4 == DAT_005c8bd8) {
    DAT_005c8bd8 = DAT_005c8bd8 + 1;
  }
  iVar5 = uVar4 * 0x50;
  puVar6 = &DAT_005b4bd8 + uVar4 * 0x14;
  for (iVar3 = 0x14; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  uVar2 = thunk_FUN_0049a380(param_2 * 0x24,0x23a,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  *(int *)(&DAT_005b4bdc + iVar5) = param_2;
  (&DAT_005b4be0)[uVar4 * 0x14] = uVar2;
  (&DAT_005b4bd8)[uVar4 * 0x14] = 0;
  uVar2 = thunk_FUN_0049a380(param_1 << 6,0x23b,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  *(int *)(&DAT_005b4be8 + iVar5) = param_1;
  (&DAT_005b4bec)[uVar4 * 0x14] = uVar2;
  (&DAT_005b4be4)[uVar4 * 0x14] = 0;
  uVar2 = thunk_FUN_0049a380(param_3 * 0x70,0x23c,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  *(int *)(&DAT_005b4c00 + iVar5) = param_3;
  *(undefined4 *)(&DAT_005b4c04 + iVar5) = uVar2;
  *(undefined4 *)(&DAT_005b4bfc + iVar5) = 0;
  uVar2 = thunk_FUN_0049a380(param_4 * 0x24,0x23d,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  *(int *)(&DAT_005b4bf4 + iVar5) = param_4;
  *(undefined4 *)(&DAT_005b4bf8 + iVar5) = uVar2;
  *(undefined4 *)(&DAT_005b4bf0 + iVar5) = 0;
  (&DAT_005b4c20)[uVar4 * 0x14] = 1;
  return uVar4;
}

