/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { describe, it } from 'mocha';
import { expect } from 'chai';
import {
  addToSet,
  arrayToSet,
  setToArray,
  areSetsEqual,
  ProjectCollections
} from '../../../src/utils/CommonCollections'
import { IOptions } from '../../../src/configs/IOptions';
import { FileUtils } from '../../../src/utils/FileUtils';
import * as fs from 'fs';
import path from 'path';

function compareFiles(filePath1: string, filePath2: string): boolean {
  const content1 = fs.readFileSync(filePath1, 'utf8');
  const content2 = fs.readFileSync(filePath2, 'utf8');
  return content1 === content2;
}

describe('test for CommonCollections', function () {
  describe('test for addToSet', function () {
    it('should add all elements from sourceSet to targetSet', ()=> {
      const targetSet = new Set<number>([1, 2]);
      const sourceSet = new Set<number>([2, 3, 4]);
      addToSet(targetSet, sourceSet);
      expect(targetSet.size).to.be.equal(4);
      expect(targetSet.has(1)).to.be.true;
      expect(targetSet.has(2)).to.be.true;
      expect(targetSet.has(3)).to.be.true;
      expect(targetSet.has(4)).to.be.true;
    });
  });
  describe('test for arrayToSet', function () {
    it('should convert an array to a set', ()=> {
      const array = [1, 2, 3];
      const set = arrayToSet(array);
      expect(set.size).to.be.equal(3);
      expect(set.has(1)).to.be.true;
      expect(set.has(2)).to.be.true;
      expect(set.has(3)).to.be.true;
    });
  });
  describe('test for setToArray', function () {
    it('should convert a set to an array', () => {
      const set = new Set<number>([1, 2, 3]);
      const array = setToArray(set);
      expect(array).to.deep.equal([1, 2, 3])
    });
  });
  describe('test for areSetsEqual', function () {
    it('should return true for equal sets', () => {
      const set1 = new Set<number>([1, 2, 3]);
      const set2 = new Set<number>([1, 2, 3]);
      expect(areSetsEqual(set1, set2)).to.be.true;
    });

    it('should return false for unequal sets', () => {
      const set1 = new Set<number>([1, 2, 3]);
      const set2 = new Set<number>([1, 2, 4]);
      expect(areSetsEqual(set1, set2)).to.be.false;
    });

    it('should return false for sets of different sizes', () => {
      const set1 = new Set<number>([1, 2]);
      const set2 = new Set<number>([1, 2, 3]);
      expect(areSetsEqual(set1, set2)).to.be.false;
    });
  });

  describe('test for ProjectWhiteListManager', function () {
    let config: IOptions = {
      mNameObfuscation : {
        mEnable: true,
        mRenameProperties: true,
        mReservedProperties: [],
        mEnableAtKeep: true
      }
    };
    let cachePath = 'test/ut/utils/obfuscation';
    describe('test for constructor', function () {
      let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
      const fileWhiteListTemp = projectWhiteListManager.fileWhiteListTemp;
      expect(fileWhiteListTemp).to.not.be.undefined;
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.structProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames?.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames?.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.stringProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileReservedInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileReservedInfo.propertyParams.size).to.be.equal(0);
      expect(projectWhiteListManager.getEnableAtKeep()).to.be.true;
      expect(projectWhiteListManager.getCachePath()).to.be.equal('test/ut/utils/obfuscation');
      expect(projectWhiteListManager.getFileWhiteListsCachePath()).to.be.equal('test/ut/utils/obfuscation/fileWhiteLists.json');
      expect(projectWhiteListManager.getProjectWhiteListCachePath()).to.be.equal('test/ut/utils/obfuscation/projectWhiteList.json');
      expect(projectWhiteListManager.getIsIncremental()).to.be.false;
      expect(projectWhiteListManager.getEnableIncrementalCache()).to.be.true;
      expect(projectWhiteListManager.getFileWhiteLists().size).to.be.equal(0);
    });
    describe('test for createFileWhiteList', function () {
      let config: IOptions = {
        mNameObfuscation : {
          mEnable: true,
          mRenameProperties: true,
          mReservedProperties: [],
          mEnableAtKeep: false
        }
      };
      let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
      const fileWhiteListTemp = projectWhiteListManager.createFileWhiteList();
      expect(fileWhiteListTemp).to.not.be.undefined;
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.globalNames).to.be.undefined;
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.propertyNames).to.be.undefined;
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.globalNames).to.be.undefined;
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames).to.be.undefined;
      expect(fileWhiteListTemp.fileKeepInfo.structProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames?.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames?.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.stringProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileReservedInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileReservedInfo.propertyParams.size).to.be.equal(0);
    });

    describe('test for clearCollectionsOftransformed and clearAllTempCollections', function () {
      let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
      const fileWhiteListTemp = projectWhiteListManager.fileWhiteListTemp;
      fileWhiteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test1');
      fileWhiteListTemp.fileKeepInfo.keepSymbol?.propertyNames.add('test1');
      fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.add('test1');
      fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.add('test1');
      fileWhiteListTemp.fileKeepInfo.structProperties.add('test1');
      fileWhiteListTemp.fileKeepInfo.exportedNames.globalNames.add('test1');
      fileWhiteListTemp.fileKeepInfo.exportedNames.propertyNames.add('test1');
      fileWhiteListTemp.fileKeepInfo.enumProperties.add('test1');
      fileWhiteListTemp.fileKeepInfo.stringProperties.add('test1');
      fileWhiteListTemp.fileReservedInfo.enumProperties.add('test1');
      fileWhiteListTemp.fileReservedInfo.propertyParams.add('test1');
      projectWhiteListManager.clearCollectionsOftransformed();
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.globalNames.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.propertyNames.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileKeepInfo.structProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames.globalNames.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames.propertyNames.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileKeepInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.stringProperties.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileReservedInfo.enumProperties.size).to.be.equal(1);
      expect(fileWhiteListTemp.fileReservedInfo.propertyParams.size).to.be.equal(1);
      fileWhiteListTemp.fileKeepInfo.structProperties.add('test1');
      fileWhiteListTemp.fileKeepInfo.enumProperties.add('test1');
      projectWhiteListManager.clearAllTempCollections();
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.keepSymbol?.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.structProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames.globalNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.exportedNames.propertyNames.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileKeepInfo.stringProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileReservedInfo.enumProperties.size).to.be.equal(0);
      expect(fileWhiteListTemp.fileReservedInfo.propertyParams.size).to.be.equal(0);
    });

    describe('test for collect FileWhiteLists', function () {
      it('should update fileWhiteList if already exists', () => {
        let projectWhiteListManagerForTest = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
        projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.structProperties.add('test1');
        projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.enumProperties.add('test2');
        projectWhiteListManagerForTest.collectTransformedFileWhiteLists('testPath1');
        const fileWhilteList: ProjectCollections.FileWhiteList | undefined = projectWhiteListManagerForTest.getFileWhiteLists().get('testPath1');
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test1')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test2')).to.be.true;
        expect(projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.structProperties.size).to.be.equal(0);
        expect(projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.enumProperties.size).to.be.equal(0);        
        projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.structProperties.add('test3');
        projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.enumProperties.add('test4');
        projectWhiteListManagerForTest.collectOriginFileWhiteLists('testPath1');
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test1')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test2')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test3')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test4')).to.be.true;
      });
      it('should create new fileWhiteList if not exists', () => {
        let projectWhiteListManagerForTest = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
        projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.structProperties.add("test3");
        projectWhiteListManagerForTest.fileWhiteListTemp.fileKeepInfo.enumProperties.add("test4");
        projectWhiteListManagerForTest.collectOriginFileWhiteLists('testPath2');
        const fileWhilteList: ProjectCollections.FileWhiteList | undefined = projectWhiteListManagerForTest.getFileWhiteLists().get('testPath2');
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test1')).to.be.false;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test2')).to.be.false;
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test3')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test4')).to.be.true;
      });
      it('should collect atKeep if is enabled', () => {
        let projectWhiteListManagerForTest = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
        let fileWhilteListTemp: ProjectCollections.FileWhiteList = projectWhiteListManagerForTest.fileWhiteListTemp;
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test1');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.propertyNames.add('test2');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.add('test3');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.add('test4');
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test5');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test6');
        fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.add('test7');
        fileWhilteListTemp.fileKeepInfo.exportedNames.propertyNames.add('test8');
        fileWhilteListTemp.fileKeepInfo.stringProperties.add('test9');
        fileWhilteListTemp.fileReservedInfo.enumProperties.add('test10');
        fileWhilteListTemp.fileReservedInfo.propertyParams.add('test11');
        projectWhiteListManagerForTest.collectOriginFileWhiteLists('testPath3');
        const fileWhilteList: ProjectCollections.FileWhiteList | undefined = projectWhiteListManagerForTest.getFileWhiteLists().get('testPath3');
        expect(fileWhilteList?.fileKeepInfo.keepSymbol?.globalNames.has('test1')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.keepSymbol?.propertyNames.has('test2')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.keepAsConsumer?.globalNames.has('test3')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.keepAsConsumer?.propertyNames.has('test4')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test5')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test6')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.exportedNames.globalNames.has('test7')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.exportedNames.propertyNames.has('test8')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.stringProperties.has('test9')).to.be.true;
        expect(fileWhilteList?.fileReservedInfo.enumProperties.has('test10')).to.be.true;
        expect(fileWhilteList?.fileReservedInfo.propertyParams.has('test11')).to.be.true;
        expect(fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.keepSymbol?.propertyNames.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.structProperties.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.enumProperties.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.exportedNames.propertyNames.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileKeepInfo.stringProperties.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileReservedInfo.enumProperties.size).to.be.equal(0);
        expect(fileWhilteListTemp.fileReservedInfo.propertyParams.size).to.be.equal(0);
      });
      it('should not collect atKeep if not enabled', () => {
        let config: IOptions = {
          mNameObfuscation : {
            mEnable: true,
            mRenameProperties: true,
            mReservedProperties: [],
            mEnableAtKeep: false
          }
        };
        let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
        let fileWhilteListTemp: ProjectCollections.FileWhiteList = projectWhiteListManager.fileWhiteListTemp;
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test1');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.propertyNames.add('test2');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.add('test3');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.add('test4');
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test5');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test6');
        fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.add('test7');
        fileWhilteListTemp.fileKeepInfo.exportedNames.propertyNames.add('test8');
        fileWhilteListTemp.fileKeepInfo.stringProperties.add('test9');
        fileWhilteListTemp.fileReservedInfo.enumProperties.add('test10');
        fileWhilteListTemp.fileReservedInfo.propertyParams.add('test11');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath4');
        const fileWhilteList: ProjectCollections.FileWhiteList | undefined = projectWhiteListManager.getFileWhiteLists().get('testPath4');
        expect(fileWhilteList?.fileKeepInfo.keepSymbol?.globalNames).to.be.undefined;
        expect(fileWhilteList?.fileKeepInfo.keepSymbol?.propertyNames).to.be.undefined;
        expect(fileWhilteList?.fileKeepInfo.keepAsConsumer?.globalNames).to.be.undefined;
        expect(fileWhilteList?.fileKeepInfo.keepAsConsumer?.propertyNames).to.be.undefined;
        expect(fileWhilteList?.fileKeepInfo.structProperties.has('test5')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.enumProperties.has('test6')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.exportedNames.globalNames.has('test7')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.exportedNames.propertyNames.has('test8')).to.be.true;
        expect(fileWhilteList?.fileKeepInfo.stringProperties.has('test9')).to.be.true;
        expect(fileWhilteList?.fileReservedInfo.enumProperties.has('test10')).to.be.true;
        expect(fileWhilteList?.fileReservedInfo.propertyParams.has('test11')).to.be.true;
      });
    });

    describe('test for createOrUpdateWhiteListCaches', function () {
      it('should write fileWhiteLists and projectWhiteList if is not incremental', () => {
        let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, false, config);
        let fileWhilteListTemp: ProjectCollections.FileWhiteList = projectWhiteListManager.fileWhiteListTemp;
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test01');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test02');
        projectWhiteListManager.collectTransformedFileWhiteLists('testPath1');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test1');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.propertyNames.add('test2');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.add('test3');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.add('test4');
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test5');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test6');
        fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.add('test7');
        fileWhilteListTemp.fileKeepInfo.exportedNames.propertyNames.add('test8');
        fileWhilteListTemp.fileKeepInfo.stringProperties.add('test9');
        fileWhilteListTemp.fileReservedInfo.enumProperties.add('test10');
        fileWhilteListTemp.fileReservedInfo.propertyParams.add('test11');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath1');
        fileWhilteListTemp.fileKeepInfo.exportedNames.propertyNames.add('test12');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath2');
        fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.add('test13');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath3');
        projectWhiteListManager.createOrUpdateWhiteListCaches();
        let fileWhiteLists = path.join(__dirname,'obfuscation/fileWhiteLists.json');
        let fileWhiteLists_expected = path.join(__dirname,'obfuscation/fileWhiteLists_expected01.json');
        let projectWhiteLists = path.join(__dirname,'obfuscation/projectWhiteList.json');
        let projectWhiteLists_expected = path.join(__dirname,'obfuscation/projectWhiteList_expected01.json');
        expect(compareFiles(fileWhiteLists, fileWhiteLists_expected)).to.be.true;
        expect(compareFiles(projectWhiteLists, projectWhiteLists_expected)).to.be.true;
      });
      it('should update fileWhiteLists and projectWhiteList if is incremental(project white list changed)', () => {
        let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, true, config);
        let fileWhilteListTemp: ProjectCollections.FileWhiteList = projectWhiteListManager.fileWhiteListTemp;
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test01');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test02');
        projectWhiteListManager.collectTransformedFileWhiteLists('testPath4');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test1');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test32');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.propertyNames.add('test2');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.add('test3');
        fileWhilteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.add('test4');
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test5');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test6');
        fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.add('test7');
        fileWhilteListTemp.fileKeepInfo.exportedNames.propertyNames.add('test8');
        fileWhilteListTemp.fileKeepInfo.stringProperties.add('test9');
        fileWhilteListTemp.fileReservedInfo.enumProperties.add('test10');
        fileWhilteListTemp.fileReservedInfo.propertyParams.add('test11');
        fileWhilteListTemp.fileReservedInfo.propertyParams.add('test31');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath4');
        fileWhilteListTemp.fileKeepInfo.exportedNames.globalNames.add('test33');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath3');
        const deletedFilesSet: Set<string> = new Set(['testPath2', 'testPathNotExists']);
        projectWhiteListManager.createOrUpdateWhiteListCaches(deletedFilesSet);
        let fileWhiteLists = path.join(__dirname,'obfuscation/fileWhiteLists.json');
        let fileWhiteLists_expected = path.join(__dirname,'obfuscation/fileWhiteLists_expected02.json');
        let projectWhiteLists = path.join(__dirname,'obfuscation/projectWhiteList.json');
        let projectWhiteLists_expected = path.join(__dirname,'obfuscation/projectWhiteList_expected02.json');
        expect(compareFiles(fileWhiteLists, fileWhiteLists_expected)).to.be.true;
        expect(compareFiles(projectWhiteLists, projectWhiteLists_expected)).to.be.true;
        expect(projectWhiteListManager.getShouldReObfuscate()).to.be.true;
      });
      it('should update fileWhiteLists and projectWhiteList if is incremental(project white list not changed)', () => {
        let projectWhiteListManager = new ProjectCollections.ProjectWhiteListManager(cachePath, true, config);
        let fileWhilteListTemp: ProjectCollections.FileWhiteList | undefined = projectWhiteListManager.fileWhiteListTemp;
        fileWhilteListTemp.fileKeepInfo.structProperties.add('test01');
        fileWhilteListTemp.fileKeepInfo.enumProperties.add('test02');
        projectWhiteListManager.collectTransformedFileWhiteLists('testPath5');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test1');
        fileWhilteListTemp.fileKeepInfo.keepSymbol?.globalNames.add('test32');
        projectWhiteListManager.collectOriginFileWhiteLists('testPath5');
        projectWhiteListManager.createOrUpdateWhiteListCaches();
        let fileWhiteLists = path.join(__dirname,'obfuscation/fileWhiteLists.json');
        let fileWhiteLists_expected = path.join(__dirname,'obfuscation/fileWhiteLists_expected03.json');
        let projectWhiteLists = path.join(__dirname,'obfuscation/projectWhiteList.json');
        let projectWhiteLists_expected = path.join(__dirname,'obfuscation/projectWhiteList_expected02.json');
        expect(compareFiles(fileWhiteLists, fileWhiteLists_expected)).to.be.true;
        expect(compareFiles(projectWhiteLists, projectWhiteLists_expected)).to.be.true;
        expect(projectWhiteListManager.getShouldReObfuscate()).to.be.false;
      });
    });
  })

  describe('test for FilePathManager', function () {
    let cachePath = 'test/ut/utils/obfuscation';
    describe('test for constructor', function () {
      it('should be initialized correctly', () => {
        const filePathManager = new ProjectCollections.FilePathManager(cachePath);
        expect(filePathManager.getFilePathsCache()).to.be.equal('test/ut/utils/obfuscation/sourceFilePaths.cache');
        expect(filePathManager.getSourceFilePaths().size).to.be.equal(0);
        expect(filePathManager.getDeletedSourceFilePaths().size).to.be.equal(0);
        expect(filePathManager.getAddedSourceFilePaths().size).to.be.equal(0);
      });
    });

    describe('test for createOrUpdateSourceFilePaths', function () {
      FileUtils.deleteFolderRecursive('test/ut/utils/testData');
      let testFilePath1 = 'test/ut/utils/testData/filePath1.ts';
      let testFilePath2 = 'test/ut/utils/testData/filePath2.ts';
      let testFilePath3 = 'test/ut/utils/testData/filePath3.ts';
      let testFilePath4 = 'test/ut/utils/testData/filePath4.ts';
      let testFilePath5 = 'test/ut/utils/testData/filePath5.json';
      FileUtils.createDirectory('test/ut/utils/testData');
      fs.writeFileSync(testFilePath1, 'test');
      fs.writeFileSync(testFilePath2, 'test');
      fs.writeFileSync(testFilePath3, 'test');
      fs.writeFileSync(testFilePath4, 'test');

      FileUtils.deleteFile(path.join(__dirname,'obfuscation/sourceFilePaths.cache'));
      it('should writeSourceFilePaths when is not incremental', () => {
        const filePathManager = new ProjectCollections.FilePathManager(cachePath);
        const filePathsSet: Set<string> = new Set();
        filePathsSet.add(testFilePath1);
        filePathsSet.add(testFilePath2);
        filePathsSet.add(testFilePath3);
        filePathsSet.add(testFilePath5);
        filePathManager.createOrUpdateSourceFilePaths(filePathsSet);
        let sourceFilePaths = path.join(__dirname,'obfuscation/sourceFilePaths.cache');
        let sourceFilePaths_expected = path.join(__dirname,'obfuscation/sourceFilePaths_expected01.cache');
        expect(compareFiles(sourceFilePaths, sourceFilePaths_expected)).to.be.true;
      });
      it('should update SourceFilePaths correctly when is incremental', () => {
        const filePathManager = new ProjectCollections.FilePathManager(cachePath);
        const filePathsSet: Set<string> = new Set();
        filePathsSet.add(testFilePath1);
        filePathsSet.add(testFilePath3);
        filePathsSet.add(testFilePath4);
        filePathManager.createOrUpdateSourceFilePaths(filePathsSet);
        let sourceFilePaths = path.join(__dirname,'obfuscation/sourceFilePaths.cache');
        let sourceFilePaths_expected = path.join(__dirname,'obfuscation/sourceFilePaths_expected02.cache');
        expect(compareFiles(sourceFilePaths, sourceFilePaths_expected)).to.be.true;
        expect(filePathManager.getAddedSourceFilePaths().has(testFilePath4)).to.be.true;
        expect(filePathManager.getDeletedSourceFilePaths().has(testFilePath2)).to.be.true;
      });
    });

    
  });
  
  describe('test for FileContentManager', function () {
    let cachePath = 'test/ut/utils/obfuscation';
    describe('test for constructor', function () {
      it('should be initialized correctly', () => {
        FileUtils.deleteFolderRecursive('test/ut/utils/obfuscation/transformed');
        const fileContentManager = new ProjectCollections.FileContentManager(cachePath, false);
        const transformedPath = 'test/ut/utils/obfuscation/transformed';
        const fileNamesMapPath = 'test/ut/utils/obfuscation/transformed/transformedFileNamesMap.json';
        expect(fileContentManager.getTransformedFilePath()).to.be.equal(transformedPath);
        expect(fileContentManager.getFileNamesMapPath()).to.be.equal(fileNamesMapPath);
        expect(fileContentManager.fileNamesMap.size).to.be.equal(0);
        expect(fileContentManager.getIsIncremental()).to.be.equal(false);
        expect(fs.existsSync(transformedPath)).to.be.equal(true);
      });
    });
    describe('test for updateFileContent', function () {
      const fileContent01: ProjectCollections.FileContent = {
        moduleInfo: {
          content: "let a = 1;\n",
          buildFilePath: "D:\\WORK\\demo\\libraryHar\\build\\default\\cache\\default\\default@HarCompileArkTS\\esmodule\\release\\libraryHar\\src\\main\\ets\\components\\test.ts",
          relativeSourceFilePath: "libraryHar/src/main/ets/components/test.ets",
          originSourceFilePath: "D:/WORK/demo/libraryHar/src/main/ets/components/test.ets",
          rollupModuleId: "D:\\WORK\\demo\\libraryHar\\src\\main\\ets\\components\\test.ets"
        },
        previousStageSourceMap: {
          version: 3,
          file: "test.ets",
          sourceRoot: "",
          sources: [
            "libraryHar/src/main/ets/components/test.ets"
          ],
          names: [],
          mappings: "AAAA,IAAI,CAAC,GAAG,CAAC,CAAC"
        }
      };
      const fileContent01_updated: ProjectCollections.FileContent = {
        moduleInfo: {
          content: "let a1 = \"1\";\n",
          buildFilePath: "D:\\WORK\\demo\\libraryHar\\build\\default\\cache\\default\\default@HarCompileArkTS\\esmodule\\release\\libraryHar\\src\\main\\ets\\components\\test.ts",
          relativeSourceFilePath: "libraryHar/src/main/ets/components/test.ets",
          originSourceFilePath: "D:/WORK/demo/libraryHar/src/main/ets/components/test.ets",
          rollupModuleId: "D:\\WORK\\demo\\libraryHar\\src\\main\\ets\\components\\test.ets"
        },
        previousStageSourceMap: {
          version: 3,
          file: "test.ets",
          sourceRoot: "",
          sources: [
            "libraryHar/src/main/ets/components/test.ets"
          ],
          names: [],
          mappings: "AAAA,IAAI,CAAC,GAAG,CAAC,CAAC"
        }
      };
      const fileContent02: ProjectCollections.FileContent = {
        moduleInfo: {
          content: "let a = 2;\n",
          buildFilePath: "D:\\WORK\\demo\\libraryHar\\build\\default\\cache\\default\\default@HarCompileArkTS\\esmodule\\release\\libraryHar\\src\\main\\ets\\components\\test2.ts",
          relativeSourceFilePath: "libraryHar/src/main/ets/components/test2.ets",
          originSourceFilePath: "D:/WORK/demo/libraryHar/src/main/ets/components/test2.ets",
          rollupModuleId: "D:\\WORK\\demo\\libraryHar\\src\\main\\ets\\components\\test2.ets"
        },
        previousStageSourceMap: {
          version: 3,
          file: "test2.ets",
          sourceRoot: "",
          sources: [
            "libraryHar/src/main/ets/components/test2.ets"
          ],
          names: [],
          mappings: "AAAA,IAAI,CAAC,GAAG,CAAC,CAAC"
        }
      };
      const fileContent03: ProjectCollections.FileContent = {
        moduleInfo: {
          content: "let a = 3;\n",
          buildFilePath: "D:\\WORK\\demo\\libraryHar\\build\\default\\cache\\default\\default@HarCompileArkTS\\esmodule\\release\\libraryHar\\src\\main\\ets\\components\\test3.ts",
          relativeSourceFilePath: "libraryHar/src/main/ets/components/test3.ets",
          originSourceFilePath: "D:/WORK/demo/libraryHar/src/main/ets/components/test3.ets",
          rollupModuleId: "D:\\WORK\\demo\\libraryHar\\src\\main\\ets\\components\\test3.ets"
        },
        previousStageSourceMap: {
          version: 3,
          file: "test3.ets",
          sourceRoot: "",
          sources: [
            "libraryHar/src/main/ets/components/test3.ets"
          ],
          names: [],
          mappings: "AAAA,IAAI,CAAC,GAAG,CAAC,CAAC"
        }
      };
      it('should writeFileContent when full compilation', () => {
        const fileContentManager = new ProjectCollections.FileContentManager(cachePath, false);
        fileContentManager.updateFileContent(fileContent01);
        fileContentManager.updateFileContent(fileContent02);
        const transformedFilePath01: string | undefined= fileContentManager.fileNamesMap.get(fileContent01.moduleInfo.originSourceFilePath!);
        const transformedFilePath02: string | undefined= fileContentManager.fileNamesMap.get(fileContent02.moduleInfo.originSourceFilePath!);
        const reservedFileContent01 = fileContentManager.readFileContent(transformedFilePath01!);
        const reservedFileContent02 = fileContentManager.readFileContent(transformedFilePath02!);
        fileContentManager.writeFileNamesMap();
        expect(reservedFileContent01).to.be.deep.equal(fileContent01);
        expect(reservedFileContent02).to.be.deep.equal(fileContent02);
      });
      it('should updateFileContent when incremental compilation', () => {
        const fileContentManager = new ProjectCollections.FileContentManager(cachePath, true);
        // before update
        fileContentManager.readFileNamesMap();
        const transformedFilePath01_before: string | undefined= fileContentManager.fileNamesMap.get(fileContent01.moduleInfo.originSourceFilePath!);
        const transformedFilePath02_before: string | undefined= fileContentManager.fileNamesMap.get(fileContent02.moduleInfo.originSourceFilePath!);
        const transformedFilePath03_before: string | undefined= fileContentManager.fileNamesMap.get(fileContent03.moduleInfo.originSourceFilePath!);
        const reservedFileContent01_before = fileContentManager.readFileContent(transformedFilePath01_before!);
        const reservedFileContent02_before = fileContentManager.readFileContent(transformedFilePath02_before!);
        expect(transformedFilePath03_before).to.be.undefined;
        expect(reservedFileContent01_before).to.be.deep.equal(fileContent01);
        expect(reservedFileContent02_before).to.be.deep.equal(fileContent02);

        // after update
        const deletedFilePath: Set<string> = new Set();
        deletedFilePath.add(fileContent02.moduleInfo.originSourceFilePath!);
        deletedFilePath.add('pathNotExists');
        fileContentManager.deleteFileContent(deletedFilePath);
        fileContentManager.updateFileContent(fileContent01_updated);
        fileContentManager.updateFileContent(fileContent03);
        const transformedFilePath01: string | undefined= fileContentManager.fileNamesMap.get(fileContent01.moduleInfo.originSourceFilePath!);
        const transformedFilePath02: string | undefined= fileContentManager.fileNamesMap.get(fileContent02.moduleInfo.originSourceFilePath!);
        const transformedFilePath03: string | undefined= fileContentManager.fileNamesMap.get(fileContent03.moduleInfo.originSourceFilePath!);
        expect(transformedFilePath02).to.be.undefined;
        const reservedFileContent01 = fileContentManager.readFileContent(transformedFilePath01!);
        const reservedFileContent03 = fileContentManager.readFileContent(transformedFilePath03!);
        expect(reservedFileContent01).to.be.deep.equal(fileContent01_updated);
        expect(reservedFileContent03).to.be.deep.equal(fileContent03);
      });
      it('should sort fileNamesMap correctly', () => {
        const fileContentManager = new ProjectCollections.FileContentManager(cachePath, false);
        const fileNamesMap = fileContentManager.fileNamesMap;
        fileNamesMap.set('file4','test');
        fileNamesMap.set('file3','test');
        fileNamesMap.set('file5','test');
        const sortedNames: string[] = fileContentManager.getSortedFiles();
        expect(sortedNames[0]).to.be.equal('file3');
        expect(sortedNames[1]).to.be.equal('file4');
        expect(sortedNames[2]).to.be.equal('file5');
      });
    });
  });
})