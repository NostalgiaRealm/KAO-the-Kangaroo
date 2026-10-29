/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401055 thunk_FUN_004a1fc0
 * Signature and identifiers may be inferred. Body: 00401055-00401059
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a1fc0(int param_1,int param_2,int param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  if (param_3 != 0) {
    piVar4 = (int *)(param_1 + 8);
    do {
      puVar6 = (undefined4 *)(piVar4[-2] * 0x20 + param_2);
      puVar5 = &DAT_005f1e38;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar5 = puVar5 + 1;
      }
      puVar6 = (undefined4 *)(piVar4[-1] * 0x20 + param_2);
      puVar5 = &DAT_005f1e58;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar5 = puVar5 + 1;
      }
      puVar6 = (undefined4 *)(*piVar4 * 0x20 + param_2);
      puVar5 = &DAT_005f1e78;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar5 = puVar5 + 1;
      }
      puVar6 = (undefined4 *)(piVar4[1] * 0x20 + param_2);
      puVar5 = &DAT_005f1e98;
      for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar5 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar5 = puVar5 + 1;
      }
      DAT_005f1e50 = piVar4[2];
      DAT_005f1e54 = piVar4[6];
      DAT_005f1e70 = piVar4[3];
      DAT_005f1e74 = piVar4[7];
      _DAT_005f1e90 = piVar4[4];
      _DAT_005f1e94 = piVar4[8];
      DAT_005f1eb0 = piVar4[5];
      DAT_005f1eb4 = piVar4[9];
      cVar1 = (DAT_005f1ea0 < 32.0) + (DAT_005f1e80 < 32.0) + (DAT_005f1e60 < 32.0) +
              (DAT_005f1e40 < 32.0);
      if (cVar1 != '\x04') {
        if (cVar1 == '\0') {
          uVar2 = 4;
          puVar6 = &DAT_005f1e38;
        }
        else {
          uVar2 = thunk_FUN_004a1900();
          puVar6 = &DAT_005f1d38;
        }
        thunk_FUN_004a1ea0(puVar6,param_4,uVar2);
      }
      piVar4 = piVar4 + 0xc;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  return;
}

