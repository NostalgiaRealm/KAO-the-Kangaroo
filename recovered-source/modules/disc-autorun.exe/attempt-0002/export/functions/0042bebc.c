/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042bebc FUN_0042bebc
 * Signature and identifiers may be inferred. Body: 0042bebc-0042bf1e
 * Decompiler message: 
 */

void FUN_0042bebc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (((*(int *)(param_1 + 0x90) != 0) && (DAT_0047d75c == 0)) &&
     ((*(ushort *)(param_1 + 0x20) & 9) == 0)) {
    local_c = param_4;
    local_14 = param_2;
    local_10 = param_3;
    local_8 = param_3;
    FUN_0042d260(*(int *)(param_1 + 0x90),0xb042,param_1,&local_14);
  }
  return;
}

