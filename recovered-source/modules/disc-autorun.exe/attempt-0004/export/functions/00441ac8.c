/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441ac8 FUN_00441ac8
 * Signature and identifiers may be inferred. Body: 00441ac8-00441ae7
 * Decompiler message: 
 */

bool FUN_00441ac8(HWND param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = DAT_0047b924;
  SendMessageA(param_1,param_2 & 0xffff,0,0);
  return iVar1 == DAT_0047b924;
}

