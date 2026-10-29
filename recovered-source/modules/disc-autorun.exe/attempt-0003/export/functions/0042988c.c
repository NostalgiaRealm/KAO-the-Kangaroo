/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042988c FUN_0042988c
 * Signature and identifiers may be inferred. Body: 0042988c-004298e4
 * Decompiler message: 
 */

void FUN_0042988c(int *param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 *puVar2;
  HWND pHVar3;
  int local_c;
  undefined4 local_8;
  
  local_8 = param_2;
  puVar2 = (undefined4 *)FUN_00402704(8);
  *puVar2 = local_8;
  pHVar3 = FUN_00429864();
  puVar2[1] = pHVar3;
  cVar1 = FUN_00429830(param_1,(int)pHVar3,&local_c);
  if (cVar1 == '\0') {
    FUN_0040f704(param_1,(int)puVar2);
  }
  else {
    FUN_0040f8dc(param_1,local_c,(int)puVar2);
  }
  return;
}

