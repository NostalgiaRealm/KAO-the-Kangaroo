/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00465970 FUN_00465970
 * Signature and identifiers may be inferred. Body: 00465970-00465ad0
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00465970(byte *param_1,int param_2)

{
  int iVar1;
  float *pfVar2;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_30 = DAT_00578d24 - (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * 20.0;
  local_2c = DAT_00578d28 + 64.0;
  local_28 = DAT_00578d2c - (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * 20.0;
  local_24 = _DAT_00578d8c + 10.0;
  local_20 = _DAT_00578d8c + 30.0;
  if (param_2 != 0) {
    pfVar2 = (float *)(param_1 + 0xc);
    local_1c = local_24;
    do {
      local_c = pfVar2[-2] - local_24;
      local_8 = pfVar2[-1] - local_20;
      local_4 = *pfVar2 - local_1c;
      local_18 = local_24 + pfVar2[1];
      local_14 = local_20 + pfVar2[2];
      local_10 = local_1c + pfVar2[3];
      iVar1 = thunk_FUN_004a61d0(&local_30,&local_c,&local_18);
      if (iVar1 != 0) {
        if (((((uint)pfVar2[10] & 0x200) != 0) && ((*param_1 & 1) == 0)) && ((int)pfVar2[0x18] < 0))
        {
          thunk_FUN_004ab700(param_1,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x200,1);
        }
        pfVar2[0x1e] = 1.4013e-45;
      }
      param_1 = param_1 + 0x200;
      pfVar2 = pfVar2 + 0x80;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

