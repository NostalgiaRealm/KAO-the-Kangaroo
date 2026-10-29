/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042a230 FUN_0042a230
 * Signature and identifiers may be inferred. Body: 0042a230-0042a284
 * Decompiler message: 
 */

LRESULT FUN_0042a230(HWND param_1,uint param_2,undefined4 param_3,undefined4 *param_4,
                    undefined4 param_5)

{
  LRESULT LVar1;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  LVar1 = 0;
  if (param_1 != (HWND)0x0) {
    local_1c = *param_4;
    local_18 = param_4[1];
    local_10 = param_5;
    local_c = DAT_0047d778 == '\x02';
    local_14 = param_3;
    local_8 = param_3;
    LVar1 = SendMessageA(param_1,0xb02f,param_2 & 0x7f,(LPARAM)&local_1c);
  }
  return LVar1;
}

