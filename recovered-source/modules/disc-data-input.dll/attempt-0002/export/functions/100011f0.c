/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100011f0 interface_table_entry_100011f0
 * Signature and identifiers may be inferred. Body: 100011f0-10001278
 * Decompiler message: 
 */

void interface_table_entry_100011f0(int param_1)

{
  int iVar1;
  
  if (DAT_1000a260 <= param_1) {
    FUN_10002f28((uint *)s_devicenum_<_NumJoys_100090bc,(uint *)s_C__xl_input_input_cpp_10009080,
                 0x91);
  }
  if (DAT_1000a564 != (int *)0x0) {
    (**(code **)(*DAT_1000a564 + 0x20))(DAT_1000a564);
    (**(code **)(*DAT_1000a564 + 8))(DAT_1000a564);
    DAT_1000a564 = (int *)0x0;
  }
  iVar1 = FUN_10001530();
  if (iVar1 == 0) {
    OutputDebugStringA(s_Joy_creation_error___100090a4);
  }
  return;
}

