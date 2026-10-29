/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a730 FUN_0040a730
 * Signature and identifiers may be inferred. Body: 0040a730-0040a77c
 * Decompiler message: 
 */

void FUN_0040a730(int param_1)

{
  char cVar1;
  int iVar2;
  double local_18;
  int local_10;
  int local_c;
  undefined1 local_8;
  
  local_10 = 1;
  cVar1 = FUN_0040a200(param_1,&local_10,&local_18);
  if ((cVar1 != '\0') && (iVar2 = FUN_00403d68(param_1), iVar2 < local_10)) {
    return;
  }
  local_8 = 0xb;
  local_c = param_1;
  FUN_00407dc0((undefined4 *)PTR_PTR_0047cbf8,&local_c,0);
  return;
}

