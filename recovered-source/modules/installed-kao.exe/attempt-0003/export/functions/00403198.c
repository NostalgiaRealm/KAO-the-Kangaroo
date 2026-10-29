/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403198 thunk_FUN_0045a4b0
 * Signature and identifiers may be inferred. Body: 00403198-0040319c
 * Decompiler message: 
 */

void thunk_FUN_0045a4b0(int param_1,int param_2,int param_3,char *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  char *pcVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  char *pcVar8;
  
  if (*(int *)(param_1 + 8) == *(int *)(param_1 + 0xc)) {
    iVar1 = *(int *)(param_1 + 8) + 0x10;
    *(int *)(param_1 + 0xc) = iVar1;
    puVar2 = (undefined4 *)
             thunk_FUN_0049a540(iVar1 * 0x1c,0xf,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
    puVar6 = *(undefined4 **)(param_1 + 0x10);
    puVar7 = puVar2;
    for (uVar3 = (uint)(*(int *)(param_1 + 8) * 0x1c) >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    for (iVar1 = 0; iVar1 != 0; iVar1 = iVar1 + -1) {
      *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
      puVar6 = (undefined4 *)((int)puVar6 + 1);
      puVar7 = (undefined4 *)((int)puVar7 + 1);
    }
    thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x10),0x11,
                       s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
    *(undefined4 **)(param_1 + 0x10) = puVar2;
  }
  uVar3 = *(uint *)(param_1 + 8);
  uVar5 = 0;
  if (uVar3 != 0) {
    pcVar4 = *(char **)(param_1 + 0x10);
    do {
      if ((*(int *)(pcVar4 + 0x18) == param_3) && (*(int *)(pcVar4 + 0x14) == param_2)) {
        _strncpy(pcVar4,param_4,0xc);
        return;
      }
      uVar5 = uVar5 + 1;
      pcVar4 = pcVar4 + 0x1c;
    } while (uVar5 < uVar3);
  }
  *(uint *)(param_1 + 8) = uVar3 + 1;
  pcVar4 = (char *)(*(int *)(param_1 + 0x10) + uVar3 * 0x1c);
  pcVar8 = pcVar4;
  for (iVar1 = 7; iVar1 != 0; iVar1 = iVar1 + -1) {
    pcVar8[0] = '\0';
    pcVar8[1] = '\0';
    pcVar8[2] = '\0';
    pcVar8[3] = '\0';
    pcVar8 = pcVar8 + 4;
  }
  *(int *)(pcVar4 + 0x18) = param_3;
  *(int *)(pcVar4 + 0x14) = param_2;
  _strncpy(pcVar4,param_4,0xc);
  return;
}

