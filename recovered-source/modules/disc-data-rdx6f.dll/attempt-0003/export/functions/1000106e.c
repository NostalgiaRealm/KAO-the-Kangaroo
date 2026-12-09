/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000106e thunk_FUN_10006040
 * Signature and identifiers may be inferred. Body: 1000106e-10001072
 * Decompiler message: 
 */

int __cdecl thunk_FUN_10006040(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  void *pvVar2;
  int iVar3;
  
  iVar3 = 1;
  piVar1 = &DAT_10031f78;
  do {
    if (*piVar1 == 0) {
      if (param_4 != 0) {
        pvVar2 = _malloc(param_1 * param_2);
        *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
        pvVar2 = _malloc(0x400);
        *(void **)(&DAT_10031d3c + iVar3 * 0x234) = pvVar2;
        (&DAT_10031d44)[iVar3 * 0x8d] = 1;
        return iVar3;
      }
      pvVar2 = _malloc(param_1 * param_2 * 4);
      *(void **)(&DAT_10031d38 + iVar3 * 0x234) = pvVar2;
      *(undefined4 *)(&DAT_10031d3c + iVar3 * 0x234) = 0;
      (&DAT_10031d44)[iVar3 * 0x8d] = 1;
      return iVar3;
    }
    piVar1 = piVar1 + 0x8d;
    iVar3 = iVar3 + 1;
  } while (piVar1 < &DAT_100bed44);
  (**(code **)(DAT_100de130 + 0xc))(s_rdx6__Internal_Error__Texture_ta_1001e590);
  return 0;
}

