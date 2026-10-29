/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e55 thunk_FUN_004315c0
 * Signature and identifiers may be inferred. Body: 00402e55-00402e59
 * Decompiler message: 
 */

void thunk_FUN_004315c0(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  int *piVar7;
  
  uVar4 = 0;
  uVar5 = DAT_00557d3c & 3;
  if (DAT_00635798 != 0) {
    piVar7 = (int *)(DAT_00635794 + 0x1c);
    puVar6 = (uint *)(DAT_00526210 + 8);
    do {
      if (puVar6[3] == 0) {
        if (((*piVar7 == 1) && (uVar5 == 0)) && ((piVar7[6] & 0x2000U) == 0)) {
          uVar3 = *(uint *)(piVar7[0x38] + 0x38 + puVar6[1] * 0x7c);
          uVar1 = *puVar6;
          *puVar6 = uVar1 + 1;
          if (uVar1 + 1 == uVar3) {
            if (*(int *)(piVar7[0x38] + 0x44 + puVar6[1] * 0x7c) == 0) {
              puVar6[3] = 1;
              *puVar6 = uVar3 - 1;
            }
            else {
              *puVar6 = 0;
            }
          }
        }
        if (*piVar7 == 3) {
          if (uVar5 == 0) {
            *puVar6 = *puVar6 + 1;
            uVar3 = thunk_FUN_00413dd0(piVar7[0x5c],puVar6[1]);
            if (uVar3 <= *puVar6) {
              *puVar6 = 0;
            }
          }
          if (((piVar7[6] & 0x2000U) != 0) && (iVar2 = piVar7[0x60], (DAT_00557d3c & 3) == 0)) {
            if (puVar6[0x10] == 0) {
              uVar3 = puVar6[0xf];
              puVar6[0xd] = puVar6[0xd] + 1;
LAB_004316cb:
              puVar6[0xf] = uVar3 + 1;
            }
            else {
              uVar3 = puVar6[0x11];
              puVar6[0x11] = uVar3 + 1;
              if (puVar6[0x10] <= uVar3 + 1) {
                uVar3 = puVar6[0xf];
                puVar6[0x11] = 0;
                puVar6[0x10] = 0;
                puVar6[0xd] = uVar3;
                puVar6[0xc] = puVar6[0xe];
                goto LAB_004316cb;
              }
            }
            puVar6[0xd] = puVar6[0xd] % *(uint *)(iVar2 + 0x20 + puVar6[0xc] * 0x18);
            puVar6[0xf] = puVar6[0xf] % *(uint *)(iVar2 + 0x20 + puVar6[0xe] * 0x18);
          }
        }
      }
      puVar6 = puVar6 + 0x14;
      piVar7 = piVar7 + 0x80;
      uVar4 = uVar4 + 1;
    } while (uVar4 < DAT_00635798);
  }
  return;
}

