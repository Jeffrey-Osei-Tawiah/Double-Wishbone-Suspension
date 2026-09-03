#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>
#include <SDL3/SDL_log.h>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include "Shader.h"


struct BoneTransform {
	glm::quat mRotation = glm::identity<glm::quat>();
	glm::vec3 mTranslation = glm::vec3(0);
	glm::vec3 mScale = glm::vec3(1);

	// convert to Local Bind Pose Matrix
	glm::mat4 ToMatrix() const;
	static BoneTransform Interpolate(const BoneTransform& a, const BoneTransform& b, float f);
};

struct VertexBoneData {
	// Can only store 254 bones in a mesh
	glm::u8vec4 boneIDs = glm::u8vec4(255);
	// convert each value to float, weights must add up to 1.0
	glm::u8vec4 skinWeights;
};

class Skeleton
{
public:
	// Definition for each bone in the skeleton
	struct Bone {
		BoneTransform mLocalBindPose;
		std::string mName;
		int mParent;
	};

	// Getter functions
	size_t GetNumBones() const { return mBones.size(); }
	const Bone& GetBone(size_t idx) const { return mBones[idx]; }
	const std::vector<Bone>& GetBones() const { return mBones; }
	const std::vector<glm::mat4>& GetGlobalInvBindPoses() const { return mGlobalInvBindPoses; }

	void SetGlobalInvBindPose(size_t idx, const glm::mat4& globalInvBindPose);
	void AddBone(const Bone& b) { mBones.push_back(b); }
	void SetBoneParent(size_t childID, size_t parentID)
	{
		mBones[childID].mParent = parentID;
	}
protected:
	// Compute the global inverse bind pose for each bone
	// (Called when loading the skeleton)
	void ComputeGlobalInvBindPose();
private:
	// The bones in the skeleton
	std::vector<Bone> mBones;
	// The global inverse bind poses for each bone
	std::vector<glm::mat4> mGlobalInvBindPoses;
};

class Animation
{
public:
	void LoadData(const aiAnimation* anim, const Skeleton* skeleton);
	// Getter functions
	size_t GetNumBones() const { return mNumBones; }
	size_t GetNumFrames() const { return mNumFrames; }
	float GetDuration() const { return mDuration; }
	float GetFrameDuration() const { return mFrameDuration; }

	// Fills the provided vector with the global (current) pose matrices
	// for each bone at the specified time in the animation.
	void GetGlobalPoseAtTime(std::vector<glm::mat4>& outPoses, 
		const class Skeleton* inSkeleton, float inTime)const;

private:
	// Number of bones for the animation
	size_t mNumBones = 0;
	// Number of frames in the animation
	size_t mNumFrames = 0;
	// Duration of animatino in seconds
	float mDuration = 0;
	// Duration of each frame in animation
	float mFrameDuration = 0;
	// Transform information for each frame on the track
	// Each index in the outer vector is a bone, inner vector is a frame
	std::vector<std::vector<BoneTransform>> mTracks;
};

struct Vertex
{
	glm::vec3 position;
	glm::vec3 Normal;
	glm::vec2 TexCoord;
	VertexBoneData BoneData;
};

struct VertexS // Skinned Vertex
{
	glm::vec3 position;
	glm::vec3 Normal;
	glm::vec2 TexCoord;
	VertexBoneData BoneData;
};

struct Texture
{
	unsigned int id;
	// can be texture_diffuse or texture_specular
	// for now
	std::string type;
	std::string path;
};

class Mesh
{
public:
	enum Layout
	{
		DEFAULT,
		HASSKELETON
	};

	Mesh(std::vector<Vertex>&, std::vector<unsigned int>&, std::vector<Texture>&);
	Mesh(std::vector<VertexS>&, std::vector<unsigned int>&, std::vector<Texture>&);
	void DestroyMesh(); // unused. TODO: use!
	void Draw(Shader *);

private: 
	Layout layout;
	void SetupMesh();
	std::vector<Vertex> vertices;
	std::vector<VertexS> sVertices;
	//std::vector<VertexBoneData> verticesBoneData; // Used for Meshes with Skeleton
	std::vector<unsigned int> indices;
	std::vector<Texture> textures;

	unsigned VAO, VBO, EBO;
};

class Model
{
public:
	Model(std::string filePath)
	{
		SDL_Log("Loading Model: %s\n", filePath.c_str());
		LoadModel(filePath);
		SDL_Log("Done Loading Model: %s\n", filePath.c_str());
	}
	void Draw(Shader*);

private:
	std::string directory;
	std::vector <Mesh> meshes;
	Skeleton* skeleton;
	std::vector<Animation*> animation;
	void LoadModel(std::string& filePath);
	void ProcessNode(const aiNode* node, const aiScene* scene);
	void ProcessMesh(const aiMesh* mesh, const aiScene* scene);
	void ProcessBone(const aiNode* parentNode, const aiNode* childNode);
	void LoadAnimations(const aiScene* scene);
	std::vector<Texture> LoadMaterialTextures(const aiMaterial* mat, const aiTextureType type, std::string typeName);
};