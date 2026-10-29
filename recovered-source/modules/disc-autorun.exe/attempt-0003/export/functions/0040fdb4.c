/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fdb4 FUN_0040fdb4
 * Signature and identifiers may be inferred. Body: 0040fdb4-0040fdc8
 * Decompiler message: 
 */

uint FUN_0040fdb4(int param_1,uint param_2)

{
  int *piVar1;
  uint uVar2;
  
  if (param_2 < *(uint *)(param_1 + 4)) {
    return -(uint)((*(byte *)(*(int *)(param_1 + 8) + ((int)param_2 >> 3)) >> (param_2 & 7) & 1) !=
                  0) & 1;
  }
  piVar1 = FUN_0040b130((int *)&DAT_0040e018,'\x01',(undefined4 *)PTR_PTR_0047cd38);
  uVar2 = FUN_0040359c(piVar1);
  return uVar2;
}

