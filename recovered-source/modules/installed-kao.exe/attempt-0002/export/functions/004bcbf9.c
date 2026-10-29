/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bcbf9 FUN_004bcbf9
 * Signature and identifiers may be inferred. Body: 004bcbf9-004bcd39
 * Decompiler message: 
 */

undefined4 FUN_004bcbf9(undefined4 param_1,undefined4 param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  
  piVar3 = (int *)FUN_004bcd3a(param_1);
  uVar2 = DAT_00647cc0;
  if ((piVar3 == (int *)0x0) || (pcVar1 = (code *)piVar3[2], pcVar1 == (code *)0x0)) {
    uVar4 = CallDLL(param_2);
  }
  else if (pcVar1 == (code *)0x5) {
    piVar3[2] = 0;
    uVar4 = 1;
  }
  else {
    if (pcVar1 != (code *)0x1) {
      DAT_00647cc0 = param_2;
      if (piVar3[1] == 8) {
        if (DAT_004e3218 < DAT_004e321c + DAT_004e3218) {
          iVar5 = (DAT_004e321c + DAT_004e3218) - DAT_004e3218;
          puVar6 = (undefined4 *)(DAT_004e3218 * 0xc + 0x4e31a8);
          do {
            *puVar6 = 0;
            puVar6 = puVar6 + 3;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        uVar4 = DAT_004e3224;
        iVar5 = *piVar3;
        if (iVar5 == -0x3fffff72) {
          DAT_004e3224 = 0x83;
        }
        else if (iVar5 == -0x3fffff70) {
          DAT_004e3224 = 0x81;
        }
        else if (iVar5 == -0x3fffff6f) {
          DAT_004e3224 = 0x84;
        }
        else if (iVar5 == -0x3fffff6d) {
          DAT_004e3224 = 0x85;
        }
        else if (iVar5 == -0x3fffff73) {
          DAT_004e3224 = 0x82;
        }
        else if (iVar5 == -0x3fffff71) {
          DAT_004e3224 = 0x86;
        }
        else if (iVar5 == -0x3fffff6e) {
          DAT_004e3224 = 0x8a;
        }
        (*pcVar1)(8,DAT_004e3224);
        DAT_004e3224 = uVar4;
      }
      else {
        piVar3[2] = 0;
        (*pcVar1)(piVar3[1]);
      }
    }
    uVar4 = 0xffffffff;
    DAT_00647cc0 = uVar2;
  }
  return uVar4;
}

