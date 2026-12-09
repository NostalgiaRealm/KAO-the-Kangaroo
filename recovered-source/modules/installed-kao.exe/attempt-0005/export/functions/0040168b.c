/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040168b thunk_FUN_0045a1c0
 * Signature and identifiers may be inferred. Body: 0040168b-0040168f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0045a1c0(int param_1,undefined *param_2,undefined4 param_3,int param_4,
                       undefined4 param_5)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  int *piVar4;
  
  DAT_0055ac48 = thunk_FUN_004a4c90();
  DAT_0055ac6c = 0;
  PTR_thunk_FUN_0045a180_004d5d90 = param_2;
  if (param_2 == (undefined *)0x0) {
    PTR_thunk_FUN_0045a180_004d5d90 = thunk_FUN_0045a180;
  }
  DAT_0055ac44 = 0;
  DAT_0055ac40 = param_1;
  DAT_0055ac4c = 0;
  DAT_0055ac58 = 0;
  if (param_1 == 0) {
    DAT_0055ac3c = 0;
  }
  else {
    DAT_0055ac3c = param_4;
    if (param_4 < 0) {
      DAT_0055ac3c = 0;
      if (*(int *)(param_1 + 0xc) != 10) {
        piVar4 = (int *)(param_1 + 0x24);
        do {
          if ((piVar4[-3] != 0) &&
             ((((int *)*piVar4 == (int *)0x0 || (*(int *)*piVar4 == 0)) && (piVar4[-6] != 2))))
          goto LAB_0045a276;
          piVar1 = piVar4 + 7;
          piVar4 = piVar4 + 0xd;
          DAT_0055ac3c = DAT_0055ac3c + 1;
        } while (*piVar1 != 10);
      }
      DAT_0055ac3c = 0;
    }
  }
LAB_0045a276:
  DAT_004d5d94 = param_3;
  DAT_0055ac60 = param_5;
  DAT_0055ac54 = DAT_0055ac48;
  _DAT_0055ac5c = DAT_0055ac48;
  if (param_1 != 0) {
    iVar2 = param_1 + DAT_0055ac3c * 0x34;
    (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
              (*(undefined4 *)(iVar2 + 0x10),*(undefined4 *)(param_1 + 0x14 + DAT_0055ac3c * 0x34),1
               ,*(undefined4 *)(param_1 + 0x2c + DAT_0055ac3c * 0x34));
    if ((*(int *)(iVar2 + 0x10) == 10) || (*(int *)(iVar2 + 0x10) == 0xb)) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
    if ((0 < *(int *)(iVar2 + 0x2c)) && (bVar3)) {
      DAT_0055ac30 = *(undefined4 *)(iVar2 + 0x2c);
      DAT_0055ac34 = 1;
      DAT_0055ac6c = iVar2;
    }
  }
  return;
}

