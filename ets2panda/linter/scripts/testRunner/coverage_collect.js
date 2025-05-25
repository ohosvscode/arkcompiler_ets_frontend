/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

const fs = require('fs');
const sourceMap = require('source-map');
const path = require('path');

const projectRoot = path.join(__dirname, '..', '..');
const coverageDir = path.join(projectRoot, 'coverage');
const coverageFile = path.join(coverageDir, 'coverage.json');
const buildDir = path.join(projectRoot, 'build');
const instrumentDir = path.join(projectRoot, 'coverage', 'build_instrument');

async function collectCoverage() {
    if (!fs.existsSync(coverageFile)) {
        console.error(`Coverage file not found: ${coverageFile}`);
        process.exit(1);
    }

    const coverageData = JSON.parse(fs.readFileSync(coverageFile, 'utf8'));
    let newCoverageData = {};

    for (let file in coverageData) {
        const mapFile = file + '.map';

        if (!fs.existsSync(mapFile)) {
            console.warn(`Source map not found for ${file}, expected file: ${mapFile}, relative path: ${relativePath}, original file: ${originalFile}`);
            continue;
        }

        const sourceMapData = JSON.parse(fs.readFileSync(mapFile, 'utf8'));

        await sourceMap.SourceMapConsumer.with(sourceMapData, null, (consumer) => {
            const statementMap = coverageData[file].statementMap;
            const functionMap = coverageData[file].functionMap;
            const branchMap = coverageData[file].branchMap;
            const sources = sourceMapData.sources;
            const sourcesRelativePath = sources[0];
            const newFile = path.join(path.dirname(mapFile), sourcesRelativePath);

            newCoverageData[newFile] = coverageData[file];
            newCoverageData[newFile].path = newFile;
            // statementMap
            for (let i in statementMap) {
                const statementStart = consumer.originalPositionFor(statementMap[i].start);
                statementMap[i].start.line = statementStart.line;
                statementMap[i].start.column = statementStart.column;
                const statementEnd = consumer.originalPositionFor(statementMap[i].end);
                statementMap[i].end.line = statementEnd.line;
                statementMap[i].end.column = statementEnd.column;
            }
            newCoverageData[newFile].statementMap = statementMap;
            // functionMap
            for (let i in functionMap) {    
                // decl
                const functionStart = consumer.originalPositionFor(functionMap[i].decl.start);
                functionMap[i].decl.start.line = functionStart.line;
                functionMap[i].decl.start.column = functionStart.column;
                const functionEnd = consumer.originalPositionFor(functionMap[i].decl.end);
                functionMap[i].decl.end.line = functionEnd.line;
                functionMap[i].decl.end.column = functionEnd.column;
                // loc
                const functionLocStart = consumer.originalPositionFor(functionMap[i].loc.start);
                functionMap[i].loc.start.line = functionLocStart.line;
                functionMap[i].loc.start.column = functionLocStart.column;
                const functionLocEnd = consumer.originalPositionFor(functionMap[i].loc.end);
                functionMap[i].loc.end.line = functionLocEnd.line;
                functionMap[i].loc.end.column = functionLocEnd.column;
                // line
                functionMap[i].line = functionStart.line;
            }
            newCoverageData[newFile].functionMap = functionMap;
            // branchMap
            for (let i in branchMap) {
                // locations
                const locations = branchMap[i].locations;
                for (let j in locations) {
                    const locationStart = consumer.originalPositionFor(locations[j].start);
                    locations[j].start.line = locationStart.line;
                    locations[j].start.column = locationStart.column;
                    const locationEnd = consumer.originalPositionFor(locations[j].end);
                    locations[j].end.line = locationEnd.line;
                    locations[j].end.column = locationEnd.column;   
                }
                branchMap[i].locations = locations;
                // loc
                const locStart = consumer.originalPositionFor(branchMap[i].loc.start);
                branchMap[i].loc.start.line = locStart.line;
                branchMap[i].loc.start.column = locStart.column;
                const locEnd = consumer.originalPositionFor(branchMap[i].loc.end);
                branchMap[i].loc.end.line = locEnd.line;
                branchMap[i].loc.end.column = locEnd.column;
                // line
                branchMap[i].line = locStart.line;
            }
            newCoverageData[newFile].branchMap = branchMap;
        });
    }

    fs.writeFileSync(
        path.join(projectRoot, 'coverage', 'newCoverage.json'),
        JSON.stringify(newCoverageData, null, 4)
    );
}

collectCoverage().catch(error => {
    console.error('Error collecting coverage:', error);
    process.exit(1);
});