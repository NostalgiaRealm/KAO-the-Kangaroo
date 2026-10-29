/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425424 FUN_00425424
 * Signature and identifiers may be inferred. Body: 00425424-004254f0
 * Decompiler message: 
 */

void FUN_00425424(int param_1,LPARAM *param_2)

{
  HWND pHVar1;
  
  if (((PTR_DAT_0047cde8[8] == '\0') || (*(int *)PTR_DAT_0047cde0 == 2)) ||
     ((*(byte *)((int)param_2 + 5) & 8) == 0)) {
    pHVar1 = CreateWindowExA(param_2[2],(LPCSTR)(param_2 + 0x13),"",param_2[1],param_2[3],param_2[4]
                             ,param_2[5],param_2[6],(HWND)param_2[7],(HMENU)0x0,DAT_0047d4d8,
                             (LPVOID)param_2[8]);
    *(HWND *)(param_1 + 0x14c) = pHVar1;
  }
  else {
    pHVar1 = CreateWindowExA(param_2[2],(LPCSTR)(param_2 + 0x13),"",param_2[1] & 0xfffff7ff,
                             param_2[3],param_2[4],param_2[5],param_2[6],(HWND)param_2[7],(HMENU)0x0
                             ,DAT_0047d4d8,(LPVOID)param_2[8]);
    *(HWND *)(param_1 + 0x14c) = pHVar1;
    if (pHVar1 != (HWND)0x0) {
      SendMessageA(pHVar1,0xcf,1,0);
    }
  }
  SendMessageA(*(HWND *)(param_1 + 0x14c),0xc,0,*param_2);
  return;
}

