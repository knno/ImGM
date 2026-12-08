import Path from "path";
import Config from "../../config.js";
import File from "../../lib/class/file.js";
import { ImGMAbort } from "../../lib/class/error.js";
import Logger from "../../lib/logging.js"
import * as str from "../../lib/utils/string.js";

export function generateGMLScript({ namespace, enums, wrappers, cfg }) {
	const ret = {
		enums: "",
		binds: "",
	};

	let lines = []

	for (const en of enums) {
		if (Config.jsdoc.docletCommentType === "multi") {
			lines.push(Config.style.spacing + "/**")
			lines.push(`${Config.style.spacing} * @enum ${en.name.toPascalCase()}`)
			if (en.comment) {
				lines.push(Config.style.spacing + ` * ${Config.jsdoc.descriptionTag} ${en.comment.split("\n")[0]}`)
			}
			lines.push(Config.style.spacing + " *")
			lines.push(Config.style.spacing + " */")
		} else {
			lines.push(Config.style.spacing + `/// @enum ${en.name.toPascalCase()}`)
			if (en.comment) {
				lines.push(Config.style.spacing + `/// ${Config.jsdoc.descriptionTag} ${en.comment.split("\n")[0]}`)
			}
		}
		lines.push(Config.style.spacing + `enum ${en.name.toPascalCase()} {`)
		for (const entry of Object.keys(en.entries)) {
			if (en.entries[entry] == null) {
				lines.push(Config.style.spacing.repeat(2) + `${entry},`)
			} else {
				lines.push(Config.style.spacing.repeat(2) + `${entry} = ${en.entries[entry]},`)
			}
		}
		lines.push(Config.style.spacing + "}")
		lines.push("")
	}

	ret.enums = lines.join("\n").trim()
	lines = [];

	for (const wr of wrappers) {
		lines.push(wr.toJsdoc(enums, namespace, 1));
		lines.push(wr.toGML(1, false));
	}

	ret.binds = lines.join("\n").trim()

	return ret;
}

function getApiName(name) {
	if (typeof name === "string") {
		return name
	}
	if (typeof name?.toPascalCase === "function") {
		return name.toPascalCase("")
	}
	if (typeof name?.get === "function") {
		return name.get()
	}
	return String(name)
}

function getRegionLabel(moduleHandle, moduleName, moduleFileName) {
	let _prefix = "";
	if (moduleHandle === "imgui") {
		return "ImGui"
	} else {
		_prefix = "ImExt"
	}
	if (moduleName) {
		return _prefix + moduleName
	}
	return moduleFileName
}

function createExportRegion(fullApi, moduleHandle, moduleName, moduleFileName) {
	const wrapperExports = fullApi.wrappers.some((wrapper) => !wrapper.isPrivate)
	const enumExports = fullApi.enums.map((apiEnum) => getApiName(apiEnum.name))
	const exports = new Set(enumExports)

	if (wrapperExports || enumExports.length > 0) {
		if (!moduleFileName) {
			throw new ImGMAbort(`Could not resolve export name for module "${moduleHandle}".`)
		}
		exports.add(moduleFileName)
	}

	const label = getRegionLabel(moduleHandle, moduleName, moduleFileName)
	return [
		`// ${label}`,
		...Array.from(exports)
			.sort((a, b) => a.localeCompare(b))
			.map((name) => `#export ${name}`),
	]
}

function replaceExportRegion(content, regionId, regionLines) {
	const eol = content.includes("\r\n") ? "\r\n" : "\n"
	const hasTrailingNewline = /\r?\n$/.test(content)
	const lines = content.split(/\r?\n/)
	if (hasTrailingNewline) {
		lines.pop()
	}

	const startMarker = `#region exports: ${regionId}`
	const endMarker = `#endregion exports: ${regionId}`
	const startIndexes = lines.reduce((indices, line, index) => {
		if (line === startMarker) indices.push(index)
		return indices
	}, [])
	const endIndexes = lines.reduce((indices, line, index) => {
		if (line === endMarker) indices.push(index)
		return indices
	}, [])

	if (startIndexes.length !== endIndexes.length || startIndexes.length > 1) {
		throw new ImGMAbort(`Invalid generated export region for "${regionId}".`)
	}

	const generatedLines = [startMarker, ...regionLines, endMarker]
	if (startIndexes.length === 1) {
		const start = startIndexes[0]
		const end = endIndexes[0]
		if (end <= start) {
			throw new ImGMAbort(`Invalid generated export region for "${regionId}".`)
		}
		lines.splice(start, end - start + 1, ...generatedLines)
	} else {
		if (lines.length > 0 && lines[lines.length - 1] !== "") {
			lines.push("")
		}
		lines.push(...generatedLines)
	}

	return lines.join(eol) + (hasTrailingNewline ? eol : "")
}

export function updateExportsScript(fullApi, moduleHandle, moduleFileName) {
	const scriptPath = Path.join(
		Config.gm.projectDir,
		"scripts",
		"__ImGM_exports",
		"__ImGM_exports.gml"
	)
	const file = new File(scriptPath)
	const moduleConfig = fullApi.modulesConfigs?.[moduleHandle]
	const requestedModuleFileName =
		fullApi.modulesConfigs?.requestedModuleHandle === moduleHandle
			? moduleFileName
			: undefined
	const exportModuleName =
		moduleConfig?.moduleFileName ??
		requestedModuleFileName ??
		(moduleHandle === "imgui"
			? "ImGui"
			: `ImExt${str.toPascalCase(moduleHandle, "")}`)
	const regionId =
		moduleConfig?.moduleName ??
		(moduleHandle === "imgui" ? "ImGui" : str.toPascalCase(moduleHandle, ""))
	const moduleName = moduleConfig?.moduleName
	const regionLines = createExportRegion(
		fullApi,
		moduleHandle,
		moduleName,
		exportModuleName
	)
	const updated = replaceExportRegion(file.content, regionId, regionLines)

	if (!process.env.DRYRUN && file.update(updated) && file.commit()) {
		Logger.info(`Updated GML exports: ${scriptPath}`, {
			type: Logger.types.FILES_UDPATE_WRITTEN,
		})
	}
}
