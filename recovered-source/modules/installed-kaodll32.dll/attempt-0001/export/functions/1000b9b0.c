/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000b9b0 FUN_1000b9b0
 * Signature and identifiers may be inferred. Body: 1000b9b0-1000b9ea
 * Decompiler message: 
 */

undefined8 __cdecl FUN_1000b9b0(int param_1,int param_2)

{
  undefined4 local_8;
  undefined4 local_4;
  
  local_8 = param_1 / param_2;
  local_4 = param_1 % param_2;
  if ((param_1 < 0) && (0 < local_4)) {
    local_8 = local_8 + 1;
    local_4 = local_4 - param_2;
  }
  return CONCAT44(local_4,local_8);
}

