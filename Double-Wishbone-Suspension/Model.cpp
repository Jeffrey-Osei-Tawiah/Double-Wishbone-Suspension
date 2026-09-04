#include "Model.h"
#include <GL/glew.h>
#include <stb_image.h>
#include <algorithm>

#include <glm/gtc/matrix_inverse.hpp>
#include "Game.h"

// Helper Functions and Classes
class AssimpGLMHelpers
{
public:

	static inline glm::mat4 ConvertMatrixToGLMFormat(const aiMatrix4x4& from)
	{
		glm::mat4 to;
		//the a,b,c,d in assimp is the row ; the 1,2,3,4 is the column
		to[0][0] = from.a1; to[1][0] = from.a2; to[2][0] = from.a3; to[3][0] = from.a4;
		to[0][1] = from.b1; to[1][1] = from.b2; to[2][1] = from.b3; to[3][1] = from.b4;
		to[0][2] = from.c1; to[1][2] = from.c2; to[2][2] = from.c3; to[3][2] = from.c4;
		to[0][3] = from.d1; to[1][3] = from.d2; to[2][3] = from.d3; to[3][3] = from.d4;
		return to;
	}

	static inline glm::vec3 GetGLMVec(const aiVector3D& vec)
	{
		return glm::vec3(vec.x, vec.y, vec.z);
	}

	static inline glm::quat GetGLMQuat(const aiQuaternion& pOrientation)
	{
		return glm::quat(pOrientation.w, pOrientation.x, pOrientation.y, pOrientation.z);
	}
};

std::vector<Texture>loadedTextures;
unsigned int LoadTextureFromFile(std::string, std::string);

// Some 3d files store the textures internally
// Write code to deal with that later
//unsigned int LoadEmbeddedTexture(aiTexture* texture);

Mesh::Mesh(std::vector<Vertex>& vertices, std::vector<unsigned int>& indices, std::vector<Texture>& textures)
{
	this->layout = DEFAULT;
	this->vertices = vertices;
	this->indices = indices;
	this->textures = textures;

	SetupMesh();
}

Mesh::Mesh(std::vector<VertexS>& vertices, std::vector<unsigned int>& indices, std::vector<Texture>& textures)
{
	this->layout = HASSKELETON;
	this->sVertices = vertices;
	this->indices = indices;
	this->textures = textures;

	SetupMesh();
}

void Mesh::DestroyMesh()
{
	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteVertexArrays(1, &VAO);
}

void Mesh::Draw(Shader* sh)
{
	int diffuseNr = 1;
	int specularNr = 1;
	for (int i = 0; i < textures.size(); i++)
	{
		glActiveTexture(GL_TEXTURE0 + i);
		std::string name = textures[i].type;
		std::string number;
		if (name == "texture_diffuse")
		{
			number = std::to_string(diffuseNr++);
		}
		else if (name == "texture_specular")
		{
			number = std::to_string(specularNr++);
		}
		glBindTexture(GL_TEXTURE_2D, textures[i].id);
		// Set Sampler2D
		sh->SetInt(name + number, i);
	}
	glActiveTexture(GL_TEXTURE0);

	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, NULL);
	glBindVertexArray(0);
}

void Mesh::SetupMesh()
{


	if (layout == HASSKELETON)
	{
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sVertices.size() * sizeof(VertexS), &sVertices[0], GL_STATIC_DRAW);

		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexS), (void*)0);

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexS), (void*)offsetof(VertexS, Normal));

		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexS), (void*)offsetof(VertexS, TexCoord));
		glEnableVertexAttribArray(3);
		glVertexAttribIPointer(3, 4, GL_UNSIGNED_BYTE, sizeof(VertexS), (void*)offsetof(VertexS, BoneData));

		glEnableVertexAttribArray(4);
		glVertexAttribPointer(4, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(VertexS), (void*)(offsetof(VertexS, BoneData) + offsetof(VertexBoneData, skinWeights)));
	}

	else if (layout == DEFAULT)
	{
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));

		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoord));
	}

	glBindVertexArray(0);
}

void Model::Draw(Shader* sh)
{
	for (Mesh& mesh : meshes)
	{
		mesh.Draw(sh);
	}
}

void Model::LoadModel(std::string& filePath)
{
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(filePath, aiProcess_FlipUVs | aiProcess_Triangulate | aiProcess_PopulateArmatureData);

	if ((!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) && !scene->mRootNode))
	{
		SDL_Log("Error Loading Model: %s\n", importer.GetErrorString());
		return;
	}

	directory = filePath.substr(0, filePath.find_last_of('/'));
	skeleton = new Skeleton();
	ProcessNode(scene->mRootNode, scene);
	if (skeleton->GetNumBones() > 0)
		Game::Instance()->AddSkeleton(filePath, skeleton);
	else
	{
		delete skeleton;
		skeleton = nullptr;
	}

	if (skeleton)
	{
		LoadAnimations(scene);
	}
}

void Model::ProcessNode(const aiNode* node, const aiScene* scene)
{

	for (unsigned int i = 0; i < node->mNumMeshes; i++)
	{
		ProcessMesh(scene->mMeshes[node->mMeshes[i]], scene);
	}

	for (unsigned int i = 0; i < node->mNumChildren; i++)
	{
		ProcessBone(node, node->mChildren[i]);
		ProcessNode(node->mChildren[i], scene);
	}
}

void Model::ProcessMesh(const aiMesh* mesh, const aiScene* scene)
{
	std::vector<unsigned int> indices;
	std::vector<Texture> textures;
	for (unsigned int i = 0; i < mesh->mNumFaces; i++)
	{
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
		{
			indices.push_back(face.mIndices[j]);
		}
	}

	std::vector<Texture> diffuseTextures = LoadMaterialTextures(scene->mMaterials[mesh->mMaterialIndex], aiTextureType_DIFFUSE, "texture_diffuse");
	std::vector<Texture> specularTextures = LoadMaterialTextures(scene->mMaterials[mesh->mMaterialIndex], aiTextureType_SPECULAR, "texture_specular");

	textures.insert(textures.end(), diffuseTextures.begin(), diffuseTextures.end());
	textures.insert(textures.end(), specularTextures.begin(), specularTextures.end());

	// Process Vertices Based on whether it has skeletons or not
	if (mesh->mNumBones > 0)
	{
		std::vector<VertexS> sVertices;

		for (unsigned int i = 0; i < mesh->mNumVertices; i++)
		{
			VertexS sVertex;

			// positions
			glm::vec3 pos;
			pos.x = mesh->mVertices[i].x;
			pos.y = mesh->mVertices[i].y;
			pos.z = mesh->mVertices[i].z;
			sVertex.position = pos;

			// Normal
			glm::vec3 normal;
			normal.x = mesh->mNormals[i].x;
			normal.y = mesh->mNormals[i].y;
			normal.z = mesh->mNormals[i].z;
			sVertex.Normal = normal;

			//Texture Coords
			glm::vec2 texCoord;
			texCoord.x = mesh->mTextureCoords[0][i].x;
			texCoord.y = mesh->mTextureCoords[0][i].y;
			sVertex.TexCoord = texCoord;

			sVertices.push_back(sVertex);
		}

		// Process Bones if it has any
		for (unsigned int i = 0; i < mesh->mNumBones; i++)
		{
			Skeleton::Bone temp;
			aiBone* bone = mesh->mBones[i];
			temp.mName = bone->mName.C_Str();


			// Register Bone if new
			auto iter = std::find_if(skeleton->GetBones().begin(), skeleton->GetBones().end(), [temp](const Skeleton::Bone& b) {
				return b.mName == temp.mName;
				});

			if (iter == skeleton->GetBones().end())
			{
				BoneTransform newBoneTransform;
				aiVector3D scale = {};
				aiVector3D rotAxis = {};
				ai_real rotAngle = 0;
				aiVector3D position = {};

				bone->mNode->mTransformation.Decompose(scale, rotAxis, rotAngle, position);

				newBoneTransform.mScale = glm::vec3(scale.x, scale.y, scale.z);
				newBoneTransform.mRotation = glm::angleAxis(rotAngle, glm::vec3(rotAxis.x, rotAxis.y, rotAxis.z));
				newBoneTransform.mTranslation = glm::vec3(position.x, position.y, position.z);

				temp.mLocalBindPose = newBoneTransform;
				skeleton->SetGlobalInvBindPose(skeleton->GetNumBones(), AssimpGLMHelpers::ConvertMatrixToGLMFormat(bone->mOffsetMatrix));
				temp.mParent = -1;

				skeleton->AddBone(temp);
			}
		}

		for (int i = 0; i < mesh->mNumBones; i++)
		{
			int boneID = 0;
			for (; boneID < skeleton->GetNumBones(); boneID++)
			{
				if (mesh->mBones[i]->mName.C_Str() == skeleton->GetBone(boneID).mName)break;
				continue;
			}
			for (int j = 0; j < mesh->mBones[i]->mNumWeights; j++)
			{


				for (int k = 0; k < 4; k++)
				{
					if (sVertices[mesh->mBones[i]->mWeights[j].mVertexId].BoneData.boneIDs[k] == 255)
					{
						sVertices[mesh->mBones[i]->mWeights[j].mVertexId].BoneData.boneIDs[k] = boneID;
						sVertices[mesh->mBones[i]->mWeights[j].mVertexId].BoneData.skinWeights[k] = mesh->mBones[i]->mWeights[j].mWeight * 255;
						break;
					}
					continue;
				}

			}
		}

		this->meshes.push_back(Mesh(sVertices, indices, textures));
		return;
	}
	else
	{
		std::vector<Vertex> vertices;
		for (unsigned int i = 0; i < mesh->mNumVertices; i++)
		{
			Vertex vertex;

			// positions
			glm::vec3 pos;
			pos.x = mesh->mVertices[i].x;
			pos.y = mesh->mVertices[i].y;
			pos.z = mesh->mVertices[i].z;
			vertex.position = pos;

			// Normal
			glm::vec3 normal;
			normal.x = mesh->mNormals[i].x;
			normal.y = mesh->mNormals[i].y;
			normal.z = mesh->mNormals[i].z;
			vertex.Normal = normal;

			//Texture Coords
			glm::vec2 texCoord;
			texCoord.x = mesh->mTextureCoords[0][i].x;
			texCoord.y = mesh->mTextureCoords[0][i].y;
			vertex.TexCoord = texCoord;

			vertices.push_back(vertex);
		}

		this->meshes.push_back(Mesh(vertices, indices, textures));
		return;
	}
}

void Model::ProcessBone(const aiNode* parentNode, const aiNode* childNode)
{
	// Find Bone associated with Parent
	int i;
	for (i = 0; i < skeleton->GetNumBones(); i++)
	{
		if (skeleton->GetBone(i).mName == parentNode->mName.C_Str())break;
		continue;
	}

	if (i < skeleton->GetNumBones())
	{
		for (int j = 0; j < skeleton->GetNumBones(); j++)
		{
			if (skeleton->GetBone(j).mName == childNode->mName.C_Str())
			{

				skeleton->SetBoneParent(j, i);
			}
		}
	}
}

void Model::LoadAnimations(const aiScene* scene)
{
	for (int i = 0; scene->mNumAnimations; i++)
	{
		const aiAnimation* anim = scene->mAnimations[i];
		Animation* temp = new Animation;

		temp->LoadData(anim, skeleton);
	}
}

std::vector<Texture> Model::LoadMaterialTextures(const aiMaterial* mat, const aiTextureType type, std::string typeName)
{
	std::vector<Texture> textures;
	for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
	{
		Texture tex;
		aiString path;

		mat->GetTexture(type, i, &path);
		bool skip = false;
		for (Texture loadedTex : loadedTextures)
		{
			if (loadedTex.path == std::string(path.C_Str()))
			{
				skip = true;
				textures.push_back(loadedTex);
				break;
			}
		}

		if (!skip)
		{
			tex.id = LoadTextureFromFile(std::string(path.C_Str()), directory);
			tex.type = typeName;
			tex.path = std::string(path.C_Str());

			loadedTextures.push_back(tex);
			textures.push_back(tex);
		}
	}

	return textures;
}

unsigned int LoadTextureFromFile(std::string path, std::string directory)
{
	std::string sFilePath = (directory + '/' + path);
	const char* filePath = sFilePath.c_str();


	unsigned int tex = 0;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);

	int w, h, channels;
	//stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(filePath, &w, &h, &channels, 3);

	if (data)
	{
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);

		stbi_image_free(data);
	}

	else
	{
		SDL_Log("Unable to load texture from file: %s", filePath);
	}

	return tex;
}

glm::mat4 BoneTransform::ToMatrix() const
{
	glm::mat4 retVal;
	retVal = glm::translate(glm::mat4(1), mTranslation);
	retVal = retVal * glm::mat4_cast(mRotation);
	retVal = glm::scale(retVal, mScale);
	return retVal;
}

BoneTransform BoneTransform::Interpolate(const BoneTransform& a, const BoneTransform& b, float f)
{
	BoneTransform retVal;
	retVal.mRotation = glm::slerp(a.mRotation, b.mRotation, f);
	retVal.mTranslation = glm::mix(a.mTranslation, b.mTranslation, f);
	retVal.mScale = glm::mix(a.mScale, b.mScale, f);
	return retVal;
}

void Skeleton::SetGlobalInvBindPose(size_t idx, const glm::mat4& globalInvBindPose)
{
	if (idx >= mGlobalInvBindPoses.size())
		mGlobalInvBindPoses.resize(idx+1);

	mGlobalInvBindPoses[idx] = globalInvBindPose;
}

// Probably won't need this when loading with Assimp
// Since by default this is already calculated and stored in aiBone
// But gonna keep it in case I'll use it for whatever reason
void Skeleton::ComputeGlobalInvBindPose()
{
	// Resize to number of bones, which automatically fills identity
	mGlobalInvBindPoses.resize(GetNumBones());

	// Step 1: Compute global bind pose for each bone
	// The global bind bose for root is just the local bind pose
	mGlobalInvBindPoses[0] = mBones[0].mLocalBindPose.ToMatrix();

	// Each remaining bone's global bind pose is it's local pose
	// multiplied by the parent's global bind pose
	for (size_t i = 0; i < mGlobalInvBindPoses.size(); i++)
	{
		glm::mat4 localMat = mBones[i].mLocalBindPose.ToMatrix();
		mGlobalInvBindPoses[i] = localMat * mGlobalInvBindPoses[mBones[i].mParent];
	}

	// Step 2: Invert each matrix
	for (size_t i = 0; i < mGlobalInvBindPoses.size(); i++)
	{
		mGlobalInvBindPoses[i] = glm::inverse(mGlobalInvBindPoses[i]);
	}
}

void Animation::LoadData(const aiAnimation* anim, const Skeleton* skeleton)
{
	mNumBones = anim->mNumChannels;
	mNumFrames = anim->mDuration;
	mFrameDuration = (1.0f / (anim->mTicksPerSecond));
	mDuration = mFrameDuration * mNumFrames;

	//resize track
	mTracks.resize(anim->mNumChannels);
	for (int i = 0; i < anim->mNumChannels; i++)
	{
		int boneID = 0;
		for (; boneID < skeleton->GetNumBones(); boneID++)
		{
			if (skeleton->GetBone(boneID).mName == anim->mChannels[i]->mNodeName.C_Str())
			{
				std::vector<BoneTransform> track(mNumFrames);

				for (int j = 0; j < anim->mChannels[i]->mNumPositionKeys; j++)
				{
					int index = 0;
					index = (anim->mChannels[i]->mPositionKeys[j].mTime / mDuration) * mNumFrames;

					track[index].mTranslation = AssimpGLMHelpers::GetGLMVec(anim->mChannels[i]->mPositionKeys[j].mValue);

				}
				for (int j = 0; j < anim->mChannels[i]->mNumRotationKeys; j++)
				{
					int index = 0;
					index = (anim->mChannels[i]->mRotationKeys[j].mTime / mDuration) * mNumFrames;

					track[index].mRotation = AssimpGLMHelpers::GetGLMQuat(anim->mChannels[i]->mRotationKeys[j].mValue);
				}
				for (int j = 0; j < anim->mChannels[i]->mNumScalingKeys; j++)
				{
					int index = 0;
					index = (anim->mChannels[i]->mScalingKeys[j].mTime / mDuration) * mNumFrames;

					track[index].mRotation = AssimpGLMHelpers::GetGLMVec(anim->mChannels[i]->mScalingKeys[j].mValue);
				}

				mTracks.insert(mTracks.begin() + boneID, track);
			}
		}
	}


	Game::Instance()->AddAnimation(anim->mName.C_Str(), this);
}

void Animation::GetGlobalPoseAtTime(std::vector<glm::mat4>& outPoses, const Skeleton* inSkeleton, float inTime) const
{
	// Resize the outPoses vector if needed
	if (outPoses.size() != mNumBones)
	{
		outPoses.resize(mNumBones);
	}

	// For now, just compute the pose for every bone at frame 0
	const int frame = 0;
	//Set the pose for the root
	//Does the root have a track

	if (mTracks[0].size() > 0)
	{
		// The global pose for the root is just its local pose
		outPoses[0] = mTracks[0][frame].ToMatrix();
	}
	else {
		outPoses[0] = glm::mat4(1.0);
	}

	const std::vector<Skeleton::Bone>& bones = inSkeleton->GetBones();
	// Now compute the global pose matrix for every other bone
	for (size_t bone = 1; bone < mNumBones; bone++)
	{
		glm::mat4 localMat = glm::mat4(1); // Identity matrix by default
		if (mTracks[bone].size() > 0)
		{
			localMat = mTracks[bone][frame].ToMatrix();
		}

		outPoses[bone] = localMat * outPoses[bones[bone].mParent];
	}

}
