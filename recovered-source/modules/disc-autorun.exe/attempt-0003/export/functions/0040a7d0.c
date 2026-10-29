/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a7d0 FUN_0040a7d0
 * Signature and identifiers may be inferred. Body: 0040a7d0-0040a88c
 * Decompiler message: 
 */

void FUN_0040a7d0(int param_1)

{
  char cVar1;
  int iVar2;
  double local_2c;
  int local_24 [2];
  double local_1c;
  undefined4 local_14;
  undefined4 uStack_10;
  int local_c;
  undefined1 local_8;
  
  local_24[0] = 1;
  local_14 = 0;
  uStack_10 = 0;
  cVar1 = FUN_0040a200(param_1,local_24,&local_1c);
  if ((cVar1 == '\0') ||
     ((iVar2 = FUN_00403d68(param_1), local_24[0] <= iVar2 &&
      (cVar1 = FUN_0040a53c(param_1,local_24,(double *)&local_14), cVar1 == '\0')))) {
    local_24[0] = 1;
    cVar1 = FUN_0040a53c(param_1,local_24,&local_2c);
    if ((cVar1 == '\0') || (iVar2 = FUN_00403d68(param_1), local_24[0] <= iVar2)) {
      local_8 = 0xb;
      local_c = param_1;
      FUN_00407dc0((undefined4 *)PTR_PTR_0047ca1c,&local_c,0);
    }
  }
  return;
}

