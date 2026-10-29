/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004116a0 FUN_004116a0
 * Signature and identifiers may be inferred. Body: 004116a0-0041177b
 * Decompiler message: 
 */

void FUN_004116a0(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6,undefined4 param_7,int param_8)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 local_114 [4];
  undefined4 local_104;
  int aiStack_100 [64];
  
  local_114[0] = param_3;
  local_114[1] = param_4;
  local_114[3] = param_6;
  local_104 = param_7;
  local_114[2] = param_5;
  puVar3 = (undefined4 *)(param_2 * 0x60 + *(int *)(param_1 + 0x40) + 0x30);
  puVar6 = local_114;
  puVar7 = puVar3;
  for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  if (param_8 != 0) {
    iVar2 = *(int *)(param_1 + 0x3c);
    aiStack_100[param_2] = 1;
    iVar5 = param_2 + 1;
    if (iVar5 < iVar2) {
      piVar4 = aiStack_100 + iVar5;
      do {
        uVar1 = puVar3[0x16];
        puVar3 = puVar3 + 0x18;
        if (((uVar1 == 0xffffffff) || (uVar1 < param_2)) || (aiStack_100[uVar1] == 0)) {
          *piVar4 = 0;
        }
        else {
          *piVar4 = 1;
          puVar6 = local_114;
          puVar7 = puVar3;
          for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar7 = *puVar6;
            puVar6 = puVar6 + 1;
            puVar7 = puVar7 + 1;
          }
        }
        iVar5 = iVar5 + 1;
        piVar4 = piVar4 + 1;
      } while (iVar5 < *(int *)(param_1 + 0x3c));
    }
  }
  return;
}

