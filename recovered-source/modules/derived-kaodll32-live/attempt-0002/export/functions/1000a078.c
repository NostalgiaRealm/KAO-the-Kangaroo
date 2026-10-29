/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000a078 FUN_1000a078
 * Signature and identifiers may be inferred. Body: 1000a078-1000a16e
 * Decompiler message: 
 */

void __cdecl FUN_1000a078(int param_1)

{
  ushort uVar1;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_14 = 0;
  while (*(short *)(param_1 + local_14 * 2) != -1) {
    uVar1 = *(ushort *)(param_1 + local_14 * 2);
    local_10 = local_14;
    local_c = local_14;
    while (*(short *)(param_1 + local_c * 2) != -1) {
      if (*(ushort *)(param_1 + local_c * 2) < uVar1) {
        uVar1 = *(ushort *)(param_1 + local_c * 2);
        local_10 = local_c;
      }
      local_c = (uint)(ushort)((short)local_c + 1);
    }
    *(undefined2 *)(param_1 + local_10 * 2) = *(undefined2 *)(param_1 + local_14 * 2);
    *(ushort *)(param_1 + local_14 * 2) = uVar1;
    local_14 = (uint)(ushort)((short)local_14 + 1);
  }
  return;
}

