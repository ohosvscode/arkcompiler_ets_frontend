import * as path from 'path';

export const ARKTSCONFIG_JSON_FILE: string = 'arktsconfig.json';
export const LSP_BUILD_CONFIG_FILE: string = 'lsp_build_config.json';
export const LSP_COMPILE_FILE: string = 'lsp_compileFileInfos.json';

export const ABC_SUFFIX: string = '.abc';

export enum LANGUAGE_VERSION {
  ARKTS_1_2 = '1.2',
  ARKTS_1_1 = '1.1',
  ARKTS_HYBRID = 'hybrid',
};

export const PANDA_SDK_PATH_FROM_SDK: string = path.join('build-tools', 'ets2panda');
export const LSP_CACHE_PATH: string = path.join('.idea', '.deveco');
