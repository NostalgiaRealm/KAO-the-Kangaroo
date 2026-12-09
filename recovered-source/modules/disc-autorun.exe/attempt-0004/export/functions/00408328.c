/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00408328 FUN_00408328
 * Signature and identifiers may be inferred. Body: 00408328-00408360
 * Decompiler message: 
 */

undefined4 FUN_00408328(byte *param_1)

{
  undefined4 uVar1;
  int local_14;
  byte *local_10;
  undefined1 local_c;
  
  uVar1 = FUN_00402b3c(param_1,&local_14);
  if (local_14 != 0) {
    local_c = 0xb;
    local_10 = param_1;
    FUN_00407dc0((undefined4 *)PTR_PTR_0047cb5c,&local_10,0);
  }
  return uVar1;
}

