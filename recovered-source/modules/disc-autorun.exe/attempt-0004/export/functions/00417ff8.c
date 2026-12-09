/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417ff8 FUN_00417ff8
 * Signature and identifiers may be inferred. Body: 00417ff8-00418067
 * Decompiler message: 
 */

void FUN_00417ff8(int *param_1,byte param_2)

{
  int *piVar1;
  byte bVar2;
  
  bVar2 = ~*(byte *)(param_1 + 2) & param_2;
  if (bVar2 != 0) {
    if ((bVar2 & 1) != 0) {
      (**(code **)(*param_1 + 0x14))();
      if (param_1[1] == 0) {
        piVar1 = FUN_0040b130((int *)&DAT_0040e188,'\x01',(undefined4 *)PTR_PTR_0047cb60);
        FUN_0040359c(piVar1);
      }
    }
    if ((bVar2 & 2) != 0) {
      FUN_00418094((int)param_1);
    }
    if ((bVar2 & 4) != 0) {
      FUN_004180c0((int)param_1);
    }
    if ((bVar2 & 8) != 0) {
      FUN_004180f0((int)param_1);
    }
    *(byte *)(param_1 + 2) = bVar2 | *(byte *)(param_1 + 2);
  }
  return;
}

