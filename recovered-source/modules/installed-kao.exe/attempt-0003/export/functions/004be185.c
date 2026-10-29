/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be185 FUN_004be185
 * Signature and identifiers may be inferred. Body: 004be185-004be1ca
 * Decompiler message: 
 */

undefined4 FUN_004be185(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)*param_1;
  if (((*piVar1 == -0x1f928c9d) && (piVar1[4] == 3)) && (piVar1[5] == 0x19930520)) {
    uVar2 = FUN_004b70c4();
    return uVar2;
  }
  if ((DAT_00647e04 != (code *)0x0) && (iVar3 = FUN_004be221(DAT_00647e04), iVar3 != 0)) {
    uVar2 = (*DAT_00647e04)(param_1);
    return uVar2;
  }
  return 0;
}

