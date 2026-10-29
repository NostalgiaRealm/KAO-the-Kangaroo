/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024eb reviewed_ilt_target_00458930
 * Signature and identifiers may be inferred. Body: 004024eb-004024ef
 * Decompiler message: 
 */

void reviewed_ilt_target_00458930(int param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  
  (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
            (*(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x14),param_2,
             *(undefined4 *)(param_1 + 0x2c));
  iVar1 = *(int *)(param_1 + 0x10);
  if (((iVar1 == 10) || (iVar1 == 0xb)) && (param_2 == 1)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if ((iVar1 == 0xc) && (param_2 == 0)) {
    bVar3 = true;
  }
  else {
    bVar3 = false;
  }
  if ((iVar1 == 0x1d) && (param_2 == 0)) {
    bVar4 = true;
  }
  else {
    bVar4 = false;
  }
  if ((0 < *(int *)(param_1 + 0x2c)) && (((bVar2 || (bVar3)) || (bVar4)))) {
    DAT_0055ac6c = param_1;
    DAT_0055ac30 = *(undefined4 *)(param_1 + 0x2c);
    DAT_0055ac34 = param_2;
  }
  return;
}

