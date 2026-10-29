/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00445620 FUN_00445620
 * Signature and identifiers may be inferred. Body: 00445620-004456ed
 * Decompiler message: 
 */

void FUN_00445620(int param_1,byte *param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  byte *pbVar7;
  byte *local_8;
  uint local_4;
  
  local_4 = 0;
  pbVar7 = *(byte **)(param_1 + 0x408);
  local_8 = pbVar7;
  if (*(int *)(param_1 + 0x414) != 0) {
    do {
      uVar6 = 0;
      param_2 = param_2 + 1;
      if (*(int *)(param_1 + 0x410) != 0) {
        do {
          bVar1 = *param_2;
          uVar4 = (uint)bVar1;
          if ((bVar1 & 0x80) == 0) {
            bVar2 = param_2[1];
            param_2 = param_2 + 2;
            uVar6 = uVar6 + uVar4;
            if (uVar4 != 0) {
              for (uVar5 = (uint)(bVar1 >> 2); uVar5 != 0; uVar5 = uVar5 - 1) {
                *(uint *)pbVar7 = CONCAT22(CONCAT11(bVar2,bVar2),CONCAT11(bVar2,bVar2));
                pbVar7 = pbVar7 + 4;
              }
              for (uVar5 = uVar4 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
                *pbVar7 = bVar2;
                pbVar7 = pbVar7 + 1;
              }
              pbVar7 = local_8 + uVar4;
              local_8 = pbVar7;
            }
          }
          else {
            iVar3 = 0x100 - uVar4;
            uVar6 = uVar6 + iVar3;
            param_2 = param_2 + 1;
            for (; iVar3 != 0; iVar3 = iVar3 + -1) {
              *pbVar7 = *param_2;
              pbVar7 = pbVar7 + 1;
              param_2 = param_2 + 1;
              local_8 = pbVar7;
            }
          }
        } while (uVar6 < *(uint *)(param_1 + 0x410));
      }
      local_4 = local_4 + 1;
    } while (local_4 < *(uint *)(param_1 + 0x414));
  }
  return;
}

