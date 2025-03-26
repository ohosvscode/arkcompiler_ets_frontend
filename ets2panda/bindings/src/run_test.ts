import { generateArkTsConfigByModules } from './arktsConfigGenerate';

if (require.main === module) {
  const projectRoot = "/home/ubuntu/tmp/deveco/MyApplication";
  const buildSdkPath = "/home/ubuntu/Tools/command-line-tools/sdk/default/openharmony/ets/ets1.2"; // External build SDK path
  generateArkTsConfigByModules(buildSdkPath, projectRoot);
}
