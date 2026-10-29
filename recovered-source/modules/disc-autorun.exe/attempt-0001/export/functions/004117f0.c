/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004117f0 FUN_004117f0
 * Signature and identifiers may be inferred. Body: 004117f0-00411871
 * Decompiler message: 
 */

LPCVOID FUN_004117f0(int param_1,SIZE_T *param_2)

{
  int *piVar1;
  LPCVOID pvVar2;
  LPCVOID extraout_ECX;
  
  if (0 < (int)*param_2) {
    *param_2 = *param_2 + 0x1fff & 0xffffe000;
  }
  pvVar2 = *(LPCVOID *)(param_1 + 4);
  if (*param_2 != *(SIZE_T *)(param_1 + 0x10)) {
    if (*param_2 == 0) {
      FUN_00406dc8(pvVar2);
      pvVar2 = (LPCVOID)0x0;
    }
    else {
      if (*(SIZE_T *)(param_1 + 0x10) == 0) {
        pvVar2 = (LPCVOID)FUN_00406d9c((uint)*(ushort *)PTR_DAT_0047cd14,*param_2);
      }
      else {
        pvVar2 = (LPCVOID)FUN_00406dac(pvVar2,*param_2,(uint)*(ushort *)PTR_DAT_0047cd14);
      }
      if (pvVar2 == (LPCVOID)0x0) {
        piVar1 = FUN_0040b130((int *)&DAT_0040dcf0,'\x01',(undefined4 *)PTR_PTR_0047cd84);
        FUN_0040359c(piVar1);
        pvVar2 = extraout_ECX;
      }
    }
  }
  return pvVar2;
}

