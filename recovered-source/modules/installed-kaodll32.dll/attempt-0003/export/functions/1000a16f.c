/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a16f FUN_1000a16f
 * Signature and identifiers may be inferred. Body: 1000a16f-1000a2aa
 * Decompiler message: 
 */

int __cdecl
FUN_1000a16f(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6,
            uint param_7)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  uint local_20;
  int local_1c;
  uint local_18;
  
  uVar1 = param_4 + param_2;
  local_1c = 0;
  for (local_18 = 0; local_18 < param_7; local_18 = local_18 + piVar2[1]) {
    piVar2 = (int *)(local_18 + param_6);
    local_20 = 0;
    while ((local_20 < piVar2[1] - 8U >> 1 &&
           (uVar3 = (*(ushort *)(local_18 + 8 + param_6 + local_20 * 2) & 0xfff) + *piVar2,
           uVar3 <= (uint)(param_4 + param_3)))) {
      if (uVar1 - 3 <= uVar3) {
        if (0xffff < uVar3 - uVar1) {
          MessageBoxA((HWND)0x0,s_Error___a_StartRVA>0xffff_10016860,s_Message_10016858,0);
        }
        if (uVar3 < uVar1) {
          *(undefined2 *)(param_1 + local_1c * 2) = 0;
        }
        else {
          *(short *)(param_1 + local_1c * 2) = (short)uVar3 - (short)uVar1;
        }
        local_1c = local_1c + 1;
      }
      local_20 = local_20 + 1;
    }
  }
  *(undefined2 *)(param_1 + local_1c * 2) = 0xffff;
  FUN_1000a078(param_1);
  return local_1c + 1;
}

