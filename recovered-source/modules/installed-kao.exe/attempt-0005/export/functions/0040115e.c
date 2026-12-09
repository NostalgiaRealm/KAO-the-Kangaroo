/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040115e thunk_FUN_00436d20
 * Signature and identifiers may be inferred. Body: 0040115e-00401162
 * Decompiler message: 
 */

void thunk_FUN_00436d20(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  uint uVar5;
  
  uVar5 = 0;
  if (DAT_00635798 != 0) {
    puVar3 = (undefined4 *)(DAT_00635794 + 0x104);
    puVar2 = (undefined4 *)(DAT_00526210 + 0xc);
    do {
      puVar3[2] = puVar2[2];
      *puVar3 = *puVar2;
      puVar3[-1] = puVar2[-1];
      puVar3[-0x29] = puVar2[-3];
      puVar3[7] = puVar2[3];
      puVar3[8] = puVar2[4];
      puVar3[9] = puVar2[5];
      puVar3[-0x26] = puVar2[-2];
      if (puVar3[-0x3a] == 3) {
        puVar3[0x1d] = puVar2[6];
        puVar3[0x1e] = puVar2[7];
        puVar3[0x1f] = puVar2[8];
        puVar3[0x11] = puVar2[9];
        *(undefined2 *)(puVar3 + 0x12) = *(undefined2 *)(puVar2 + 10);
        puVar3[0x10] = (uint)*(ushort *)((int)puVar2 + 0x2a);
        if ((puVar3[-0x34] & 0x2000) != 0) {
          iVar1 = puVar3[0x26];
          *(undefined4 *)(iVar1 + 0x2f0) = puVar2[0xc];
          *(undefined4 *)(iVar1 + 0x2ec) = puVar2[0xb];
          *(undefined4 *)(iVar1 + 0x2f8) = puVar2[0xe];
          *(undefined4 *)(iVar1 + 0x2f4) = puVar2[0xd];
          *(undefined4 *)(iVar1 + 0x300) = puVar2[0x10];
          *(undefined4 *)(iVar1 + 0x2fc) = puVar2[0xf];
          if ((puVar2[0xb] == 0) && (puVar2[0xd] == 0)) {
            uVar4 = 0;
          }
          else {
            uVar4 = 1;
          }
          *(undefined4 *)(iVar1 + 0x408) = uVar4;
        }
      }
      puVar2 = puVar2 + 0x14;
      puVar3 = puVar3 + 0x80;
      uVar5 = uVar5 + 1;
    } while (uVar5 < DAT_00635798);
  }
  thunk_FUN_004aab00(DAT_00557d3c & 3);
  return;
}

